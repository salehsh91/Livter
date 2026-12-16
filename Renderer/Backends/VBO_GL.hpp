#pragma once

#include <iostream>
#ifdef __ANDROID__
    #include <GLES2/gl2.h>
#elif defined(_WIN32)
    #include <glad/glad.h>
#endif

class VBO_GL{
    public:
        GLuint VBO = 0;
        float* vertices;
        size_t count;
        int ras = 8;

        void CreateVBO()
        {
            glGenBuffers(1, &this->VBO);
            this->Bind();
        }

        void Add_Data()
        {
            this->Bind();
            glBufferData(
                GL_ARRAY_BUFFER,
                this->count * this->ras * sizeof(float),
                this->vertices,
                GL_STATIC_DRAW
            );
        }

        void Bind(){
            if(this->VBO == 0){std::cout << "Not Created VBO";return;}
            glBindBuffer(GL_ARRAY_BUFFER, this->VBO);
        }
};