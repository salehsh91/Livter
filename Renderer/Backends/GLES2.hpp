
#pragma once

#include <SDL3/SDL.h>
#include <GLES2/gl2.h>

#include <cstring>
#include <sstream>
#include <string>
#include <vector>
#include <cstddef>
#include <iostream>

#include "Shaders.hpp"
#include "VBO_GL.hpp"

class OpenGLES2
{
public:

    SDL_Window* window = nullptr;
    SDL_GLContext context = nullptr;

    int setting = 0;

    // -----------------------------
    // SDL Initialization
    // -----------------------------

    bool Init_to_SDL(
        const char* title,
        int width,
        int height
    )
    {
        if (!SDL_Init(SDL_INIT_VIDEO))
            return false;

        SDL_GL_SetAttribute(
            SDL_GL_CONTEXT_PROFILE_MASK,
            SDL_GL_CONTEXT_PROFILE_ES
        );

        SDL_GL_SetAttribute(
            SDL_GL_CONTEXT_MAJOR_VERSION,
            2
        );

        SDL_GL_SetAttribute(
            SDL_GL_CONTEXT_MINOR_VERSION,
            0
        );

        SDL_GL_SetAttribute(
            SDL_GL_DEPTH_SIZE,
            24
        );

        window = SDL_CreateWindow(
            title,
            width,
            height,
            SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE
        );

        if (!window)
            return false;

        return true;
    }

    // -----------------------------
    // Create Context
    // -----------------------------

    bool CreateContext()
    {
        if (!window)
            return false;

        context = SDL_GL_CreateContext(window);

        if (!context)
            return false;

        SDL_GL_MakeCurrent(window, context);

        Setting(true, false, false, false);

        return true;
    }

    // -----------------------------
    // Settings
    // -----------------------------

    void Setting(
        bool depth,
        bool blend,
        bool cull,
        bool scissor
    )
    {
        setting = 0;

        if (depth)
        {
            glEnable(GL_DEPTH_TEST);
            setting += 1000;
        }
        else
            glDisable(GL_DEPTH_TEST);

        if (blend)
        {
            glEnable(GL_BLEND);
            glBlendFunc(
                GL_SRC_ALPHA,
                GL_ONE_MINUS_SRC_ALPHA
            );

            setting += 100;
        }
        else
            glDisable(GL_BLEND);

        if (cull)
        {
            glEnable(GL_CULL_FACE);
            setting += 10;
        }
        else
            glDisable(GL_CULL_FACE);

        if (scissor)
        {
            glEnable(GL_SCISSOR_TEST);
            setting += 1;
        }
        else
            glDisable(GL_SCISSOR_TEST);
    }

    // -----------------------------
    // Viewport
    // -----------------------------

    void SetViewport(int width, int height)
    {
        glViewport(0, 0, width, height);
    }

    // -----------------------------
    // Background
    // -----------------------------

    void SetBackgroundColor(
        float r,
        float g,
        float b,
        float a = 1.0f
    )
    {
        glClearColor(r, g, b, a);
    }

    // -----------------------------
    // Clear
    // -----------------------------

    void Clear()
    {
        GLbitfield flags = GL_COLOR_BUFFER_BIT;

        if (setting >= 1000)
            flags |= GL_DEPTH_BUFFER_BIT;

        glClear(flags);
    }

    // -----------------------------
    // Render
    // -----------------------------

    void Render()
    {
        if (window)
            SDL_GL_SwapWindow(window);
    }

    // -----------------------------
    // Create Shader
    // -----------------------------

    GLuint CreateShader(
        Shaders ShaderManager,
        const char* type = "v"
    )
    {
        const char* glsl = ShaderManager.GLED2;

        if (!glsl)
            return 0;

        GLenum shaderType = GL_VERTEX_SHADER;

        if (strcmp(type, "f") == 0)
            shaderType = GL_FRAGMENT_SHADER;

        GLuint shader = glCreateShader(shaderType);

        glShaderSource(
            shader,
            1,
            &glsl,
            nullptr
        );

        glCompileShader(shader);

        GLint success = 0;

        glGetShaderiv(
            shader,
            GL_COMPILE_STATUS,
            &success
        );

        if (!success)
        {
            char error[1024];

            glGetShaderInfoLog(
                shader,
                sizeof(error),
                nullptr,
                error
            );

            std::cout << "Shader Error:\n"
                      << error << std::endl;

            glDeleteShader(shader);
            return 0;
        }

        return shader;
    }

    // -----------------------------
    // Create Program
    // -----------------------------

    GLuint CreateProgram(
        GLuint vertexShader,
        GLuint fragmentShader
    )
    {
        if (!vertexShader || !fragmentShader)
            return 0;

        GLuint program = glCreateProgram();

        glAttachShader(program, vertexShader);
        glAttachShader(program, fragmentShader);

        glLinkProgram(program);

        GLint success = 0;

        glGetProgramiv(
            program,
            GL_LINK_STATUS,
            &success
        );

        if (!success)
        {
            char error[1024];

            glGetProgramInfoLog(
                program,
                sizeof(error),
                nullptr,
                error
            );

            std::cout << "Program Error:\n"
                      << error << std::endl;

            glDeleteProgram(program);
            return 0;
        }

        return program;
    }

    // -----------------------------
    // Read Attributes
    // -----------------------------

    std::vector<std::pair<std::string, int>>
    ReadAttributes(const char* glsl)
    {
        std::vector<std::pair<std::string, int>> attributes;

        if (!glsl)
            return attributes;

        std::stringstream stream(glsl);
        std::string line;

        while (std::getline(stream, line))
        {
            std::stringstream words(line);

            std::string keyword;
            std::string type;
            std::string name;

            words >> keyword;

            if (keyword != "attribute")
                continue;

            words >> type >> name;

            if (type.empty() || name.empty())
                continue;

            if (!name.empty() && name.back() == ';')
                name.pop_back();

            int components = 0;

            if (type == "float")
                components = 1;
            else if (type == "vec2")
                components = 2;
            else if (type == "vec3")
                components = 3;
            else if (type == "vec4")
                components = 4;

            if (components > 0)
                attributes.push_back({name, components});
        }

        return attributes;
    }

    // -----------------------------
    // Program VBO
    // -----------------------------

    void Program_VBO(
        VBO_GL& vbo,
        GLuint program,
        Shaders ShaderManager
    )
    {
        const char* glsl = ShaderManager.GLED2;

        if (!vbo.VBO || !program || !glsl)
            return;

        glUseProgram(program);

        vbo.Bind();

        auto attributes = ReadAttributes(glsl);

        int stride = 0;

        for (const auto& attribute : attributes)
            stride += attribute.second;

        if (stride == 0)
            return;

        int offset = 0;

        for (const auto& attribute : attributes)
        {
            GLint location = glGetAttribLocation(
                program,
                attribute.first.c_str()
            );

            if (location < 0)
            {
                offset += attribute.second;
                continue;
            }

            glEnableVertexAttribArray(location);

            glVertexAttribPointer(
                location,
                attribute.second,
                GL_FLOAT,
                GL_FALSE,
                stride * sizeof(float),
                reinterpret_cast<void*>(
                    static_cast<uintptr_t>(
                        offset * sizeof(float)
                    )
                )
            );

            offset += attribute.second;
        }
    }

    // -----------------------------
    // Draw
    // -----------------------------

    void DrawTriangle(
        VBO_GL& vbo,
        GLuint program,
        Shaders ShaderManager
    )
    {
        if (!vbo.VBO || !program)
            return;

        Program_VBO(vbo, program, ShaderManager);

        auto attributes = ReadAttributes(
            ShaderManager.GLED2
        );

        int stride = 0;

        for (const auto& attribute : attributes)
            stride += attribute.second;

        if (stride == 0)
            return;

        GLsizei vertexCount =
            static_cast<GLsizei>(vbo.count / stride);

        glDrawArrays(
            GL_TRIANGLES,
            0,
            vertexCount
        );
    }

    // -----------------------------
    // Quit
    // -----------------------------

    void Quit()
    {
        if (context)
        {
            SDL_GL_DestroyContext(context);
            context = nullptr;
        }

        if (window)
        {
            SDL_DestroyWindow(window);
            window = nullptr;
        }

        SDL_Quit();
    }
};
