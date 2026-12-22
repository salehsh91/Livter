#pragma once
#ifdef __ANDROID__
    #include <GLES2/gl2.h>
#elif defined(_WIN32)
    #include <glad/glad.h>
#endif

class Shaders{
    public:
        const char* GL2_1;
        const char* GLES2;

        GLuint shader = 0;
};

class Program{
    public:
        GLuint program = 0;
        Shaders vertex;
        Shaders fragment;
};