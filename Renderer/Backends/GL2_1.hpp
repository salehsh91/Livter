#pragma once

#include <SDL3/SDL.h>
#include <glad/glad.h>
#include <cstring>
#include <sstream>
#include <string>
#include <vector>
#include "VBO_GL.hpp"
#include "Shaders.hpp"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>


struct Attribute
{
    std::string name;
    int count;
};

class OpenGL2_1
{
public:
    
    SDL_Window* window = nullptr;
    SDL_GLContext context = nullptr;
    int setting = 0;
    const char** vertexDATA = nullptr;
    int CountVertexData = 0;

    void Init_to_SDL()
    {
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
        SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
        SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);
    }

    SDL_GLContext CreateContext(SDL_Window* window)
    {
        this->window = window;
        this->context = SDL_GL_CreateContext(window);
        if (!this->context){return nullptr;};
        if (!gladLoadGL()){this->Quit();return nullptr;};
        this->Setting(true, false, false, false);
        return this->context;  
    }


    GLuint CreateShader(Shaders ShaderManager ,const char* type = "v"){
        const char* glsl = ShaderManager.GL2_1;
        auto shadertype = GL_VERTEX_SHADER;
        if (strcmp(type, "f") == 0)
        {shadertype = GL_FRAGMENT_SHADER;}
       
        GLuint shader = glCreateShader(shadertype);

        glShaderSource(shader, 1, &glsl, nullptr);

        glCompileShader(shader);
        GLint success = GL_FALSE;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

        if (success == GL_FALSE)
        {
            glDeleteShader(shader);
            return 0;
        }

        return shader;
    }

    void CreateShaders(Program& program){
        program.vertex.shader = this->CreateShader(program.vertex,"v");
        program.fragment.shader = this->CreateShader(program.fragment,"f");
    }

    void CreateProgram(Program& programClass,const char* vertexData[]){
        int count = 0;
        while(vertexData[count] != nullptr){count++;}
        GLuint program = glCreateProgram();
        glAttachShader(program,programClass.vertex.shader);
        glAttachShader(program,programClass.fragment.shader);
        glLinkProgram(program);
        GLint success = GL_FALSE;
        glGetProgramiv(program, GL_LINK_STATUS, &success);
        if(success == GL_FALSE){glDeleteProgram(program);return;}
        else{programClass.program = program;}
        
    }

    GLuint CreateVBO(){
        GLuint VBO = 0;
        glGenBuffers(1, &VBO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        return VBO;
    }
    

    void Program_VBO(VBO_GL VBO,Program program)
    {   const char* glsl = program.vertex.GL2_1;
        glUseProgram(program.program);
        glBindBuffer(GL_ARRAY_BUFFER, VBO.VBO);

        std::vector<Attribute> Ats = this->ReadAttributes(glsl);

        int stride = 0;
        for (const auto& attr : Ats)
        {
            stride += attr.count;
        }

        int offset = 0;

        for (const auto& attr : Ats)
        {
            GLint location = glGetAttribLocation(program.program, attr.name.c_str());

            if (location != -1)
            {
                glVertexAttribPointer(
                    location,
                    attr.count,
                    GL_FLOAT,
                    GL_FALSE,
                    stride * sizeof(float),
                    (void*)(offset * sizeof(float))
                );

                glEnableVertexAttribArray(location);
            }

            offset += attr.count;
        }
    }

    GLint GetLocationUniform(Program program, const char* UniformName){
        return glGetUniformLocation(program.program, UniformName);
    }
    void MatrixToGPU(Program program, GLint location,const glm::mat4& matrix){
        glUseProgram(program.program);
        glUniformMatrix4fv(location,1,GL_FALSE,glm::value_ptr(matrix));
    }

    std::vector<Attribute> ReadAttributes(const char* shader)
    {
    std::stringstream stream(shader);
    std::string line;
    std::vector<Attribute> Ats;
    while (std::getline(stream, line))
    {
        std::istringstream parts(line);

        std::string keyword;
        std::string type;
        std::string name;

        parts >> keyword >> type >> name;
        if (keyword == "attribute")
        {
            if (!name.empty() && name.back() == ';')
                name.pop_back();

            int count = 0;

            if (type == "float") count = 1;
            else if (type == "vec2") count = 2;
            else if (type == "vec3") count = 3;
            else if (type == "vec4") count = 4;

            if (count > 0)
                Ats.push_back({name, count});
        }
        
    }
    return Ats;
    }

    void DrawTriangle(int count){
    glDrawArrays(GL_TRIANGLES, 0, count);
    }

    void SetViewport(int w,int h){
        glViewport(0, 0, w, h);
    }

    void SetBackgroundColor(GLfloat R,GLfloat G,GLfloat B,GLfloat A){
        glClearColor(R,G,B,A);
    }

    int Setting(bool DEPTH_TEST, bool BLEND, bool CULL_FACE, bool SCISSOR_TEST)
    {
        if (!this->context)return -1;
        int result = 0;
        glDisable(GL_DEPTH_TEST);
        glDisable(GL_BLEND);
        glDisable(GL_CULL_FACE);
        glDisable(GL_SCISSOR_TEST);
        if (DEPTH_TEST){glEnable(GL_DEPTH_TEST);glDepthFunc(GL_LESS);glDepthMask(GL_TRUE);result += 1000;}
        if (BLEND){glEnable(GL_BLEND);glBlendEquation(GL_FUNC_ADD);glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);result += 100;}
        if (CULL_FACE){glEnable(GL_CULL_FACE);glCullFace(GL_BACK);glFrontFace(GL_CCW);result += 10;}
        if (SCISSOR_TEST){glEnable(GL_SCISSOR_TEST);result += 1;}
        this->setting = result;
        glEnable(GL_MULTISAMPLE);
        return result;
    }

    void Clear()
    {
    if(this->setting >= 1000){glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);}
    else{glClear(GL_COLOR_BUFFER_BIT);}
    }

    void Render()
    {
        SDL_GL_SwapWindow(this->window);
    }

    void Quit(){
        if(this->context){SDL_GL_DestroyContext(this->context);this->context = nullptr;}
    }

    
};