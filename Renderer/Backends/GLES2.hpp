#pragma once

#include <SDL3/SDL.h>
#include <GLES2/gl2.h>
#include <cstdint>
#include <cstring>
#include <sstream>
#include <string>
#include <vector>
#include <cstddef>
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

class OpenGLES2
{
public:

    SDL_Window* window = nullptr;
    SDL_GLContext context = nullptr;

    int setting = 0;

    // -------------------------
    // SDL
    // -------------------------

    void Init_to_SDL()
    {
        SDL_GL_SetAttribute(
            SDL_GL_CONTEXT_PROFILE_MASK,
            SDL_GL_CONTEXT_PROFILE_ES
        );

        SDL_GL_SetAttribute(
            SDL_GL_CONTEXT_MAJOR_VERSION, 2
        );

        SDL_GL_SetAttribute(
            SDL_GL_CONTEXT_MINOR_VERSION, 0
        );

        SDL_GL_SetAttribute(
            SDL_GL_DEPTH_SIZE, 24
        );
    }

    SDL_GLContext CreateContext(SDL_Window* window)
    {
        if (!window)
            return nullptr;

        this->window = window;

        context = SDL_GL_CreateContext(window);

        if (!context)
            return nullptr;

        

        Setting(true, false, false, false);

        return context;
    }

    // -------------------------
    // Shader
    // -------------------------

    GLuint CreateShader(Shaders ShaderManager ,const char* type = "v")
    {
        const char* glsl = ShaderManager.GLES2;
        if (!glsl)
            return 0;

        GLenum shaderType = GL_VERTEX_SHADER;

        if (strcmp(type, "f") == 0)
            shaderType = GL_FRAGMENT_SHADER;

        GLuint shader = glCreateShader(shaderType);

        if (!shader)
            return 0;

        glShaderSource(shader, 1, &glsl, nullptr);

        glCompileShader(shader);

        GLint success = GL_FALSE;

        glGetShaderiv(
            shader,
            GL_COMPILE_STATUS,
            &success
        );

        if (!success)
        {
            GLint length = 0;

            glGetShaderiv(
                shader,
                GL_INFO_LOG_LENGTH,
                &length
            );

            if (length > 1)
            {
                std::vector<char> log(length);

                glGetShaderInfoLog(
                    shader,
                    length,
                    nullptr,
                    log.data()
                );

                SDL_Log("Shader error: %s", log.data());
            }

            glDeleteShader(shader);
            return 0;
        }

        return shader;
    }

    void CreateShaders(Program& program){
        program.vertex.shader = this->CreateShader(program.vertex,"v");
        program.fragment.shader = this->CreateShader(program.fragment,"f");
    }

    // -------------------------
    // Program
    // -------------------------

    void CreateProgram(
        Program& programClass,
        const char* vertexData[] = nullptr
    )
    {
        if (!vertexshader || !fragmentshader)
            return 0;

        GLuint program = glCreateProgram();

        if (!program)
            return 0;

        glAttachShader(program, vertexshader);
        glAttachShader(program, fragmentshader);

        glLinkProgram(program);

        GLint success = GL_FALSE;

        glGetProgramiv(
            program,
            GL_LINK_STATUS,
            &success
        );

        if (!success)
        {
            GLint length = 0;

            glGetProgramiv(
                program,
                GL_INFO_LOG_LENGTH,
                &length
            );

            if (length > 1)
            {
                std::vector<char> log(length);

                glGetProgramInfoLog(
                    program,
                    length,
                    nullptr,
                    log.data()
                );

                SDL_Log("Program error: %s", log.data());
            }

            glDeleteProgram(program);
            return 0;
        }

        programClass.program = program;
    }

    // -------------------------
    // VBO
    // -------------------------

    

    

    // -------------------------
    // Read Attributes
    // -------------------------

    std::vector<Attribute> ReadAttributes(
        const char* shader
    )
    {
        std::stringstream stream(shader ? shader : "");
        std::string line;

        std::vector<Attribute> Ats;

        while (std::getline(stream, line))
        {
            std::istringstream parts(line);

            std::string keyword;
            std::string type;
            std::string name;

            parts >> keyword;

            if (keyword != "attribute")
                continue;

            parts >> type;

            // Support precision qualifiers
            if (type == "highp" ||
                type == "mediump" ||
                type == "lowp")
            {
                parts >> type;
            }

            parts >> name;

            if (!name.empty() && name.back() == ';')
                name.pop_back();

            int count = 0;

            if (type == "float") count = 1;
            else if (type == "vec2") count = 2;
            else if (type == "vec3") count = 3;
            else if (type == "vec4") count = 4;

            if (count > 0 && !name.empty())
                Ats.push_back({ name, count });
        }

        return Ats;
    }

    // -------------------------
    // Connect VBO to Shader
    // -------------------------

    void Program_VBO(VBO_GL VBO,Program& program)
    {
        const char* glsl = program.vertex.GLES2;
        if (!VBO.VBO || !program.program || !glsl)
            return;

        
        glUseProgram(program.program);

        glBindBuffer(GL_ARRAY_BUFFER, VBO.VBO);

        std::vector<Attribute> Ats =
            ReadAttributes(glsl);

        int stride = 0;

        for (const auto& attr : Ats)
            stride += attr.count;

        int offset = 0;

        for (const auto& attr : Ats)
        {
            GLint location = glGetAttribLocation(
                program.program,
                attr.name.c_str()
            );

            if (location != -1)
            {
                glVertexAttribPointer(
                    location,
                    attr.count,
                    GL_FLOAT,
                    GL_FALSE,
                    stride * sizeof(float),
                    reinterpret_cast<void*>(
                        static_cast<std::uintptr_t>(
                            offset * sizeof(float)
                        )
                    )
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

    // -------------------------
    // Draw
    // -------------------------

    void DrawTriangle(int count)
    {
        glDrawArrays(
            GL_TRIANGLES,
            0,
            count
        );
    }

    // -------------------------
    // Viewport
    // -------------------------

    void SetViewport(int w, int h)
    {
        glViewport(0, 0, w, h);
    }

    // -------------------------
    // Background
    // -------------------------

    void SetBackgroundColor(
        GLfloat R,
        GLfloat G,
        GLfloat B,
        GLfloat A
    )
    {
        glClearColor(R, G, B, A);
    }

    // -------------------------
    // Settings
    // -------------------------

    int Setting(
        bool DEPTH_TEST,
        bool BLEND,
        bool CULL_FACE,
        bool SCISSOR_TEST
    )
    {
        if (!context)
            return -1;

        int result = 0;

        glDisable(GL_DEPTH_TEST);
        glDisable(GL_BLEND);
        glDisable(GL_CULL_FACE);
        glDisable(GL_SCISSOR_TEST);

        if (DEPTH_TEST)
        {
            glEnable(GL_DEPTH_TEST);
            glDepthFunc(GL_LESS);
            glDepthMask(GL_TRUE);

            result += 1000;
        }

        if (BLEND)
        {
            glEnable(GL_BLEND);
            glBlendEquation(GL_FUNC_ADD);

            glBlendFunc(
                GL_SRC_ALPHA,
                GL_ONE_MINUS_SRC_ALPHA
            );

            result += 100;
        }

        if (CULL_FACE)
        {
            glEnable(GL_CULL_FACE);
            glCullFace(GL_BACK);
            glFrontFace(GL_CCW);

            result += 10;
        }

        if (SCISSOR_TEST)
        {
            glEnable(GL_SCISSOR_TEST);
            result += 1;
        }

        setting = result;

        return result;
    }

    // -------------------------
    // Clear
    // -------------------------

    void Clear()
    {
        GLbitfield mask = GL_COLOR_BUFFER_BIT;

        if (setting >= 1000)
            mask |= GL_DEPTH_BUFFER_BIT;

        glClear(mask);
    }

    // -------------------------
    // Render
    // -------------------------

    void Render()
    {
        if (window)
            SDL_GL_SwapWindow(window);
    }

    // -------------------------
    // Quit
    // -------------------------

    void Quit()
    {
        if (context){SDL_GL_DestroyContext(context);context = nullptr;}setting = 0;
    }
};
