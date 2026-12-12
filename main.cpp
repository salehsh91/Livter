#ifdef __ANDROID__
    #define LIVTER_ANDROID

#elif defined(_WIN32)
    #define LIVTER_WINDOWS

#endif


#ifdef __ANDROID__

    #include <SDL3/SDL_main.h>
    #include "Renderer/Backends/GLES2.hpp"

    using Renderer = OpenGLES2;

#elif defined(_WIN32)

    #include "Renderer/Backends/GL2_1.hpp"

    using Renderer = OpenGL2_1;

#else

    #error Unsupported platform

#endif
#include <SDL3/SDL.h>
#include "Renderer/Backends/Shaders.hpp"
#include "Renderer/Backends/VBO_GL.hpp"



int main(int argc, char* argv[]){
    Shaders vertex_Text;
    vertex_Text.GL2_1 = R"(
attribute vec3 color;
attribute vec2 texCoord;

varying vec3 vertexColor;
varying vec2 UV;

void main()
{
    gl_Position = vec4(position, 0.0, 1.0);

    vertexColor = color;
    UV = texCoord;
}
    )";
    vertex_Text.GLED2 = R"(
attribute vec2 position;
attribute vec3 color;
attribute vec2 texCoord;

varying vec3 vertexColor;
varying vec2 UV;

void main()
{
    gl_Position = vec4(position, 0.0, 1.0);

    vertexColor = color;
    UV = texCoord;
}
    )";
     

    Shaders fragment_Text;
    fragment_Text.GL2_1 = R"(
varying vec3 vertexColor;
varying vec2 UV;
void main()
{
    gl_FragColor = vec4(vertexColor, 1.0);
}
    )";
    fragment_Text.GLED2 = R"(
precision mediump float;

varying vec3 vertexColor;
varying vec2 UV;

void main()
{
    gl_FragColor = vec4(vertexColor, 1.0);
}
    )";
    Renderer renderer;
    if (!SDL_Init(SDL_INIT_VIDEO)){return 0;}
    renderer.Init_to_SDL();
    SDL_Window* window = SDL_CreateWindow("test",800,600,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);
    int w;
    int h;
    SDL_GLContext context = renderer.CreateContext(window);
    if (!context){SDL_Log("Context error: %s", SDL_GetError());SDL_DestroyWindow(window);SDL_Quit();return 1;}
    SDL_GetWindowSize(window,&w,&h);
    renderer.SetViewport(w,h);
    GLuint vertex = renderer.CreateShader(vertex_Text);
    GLuint fragment = renderer.CreateShader(fragment_Text,"f");
    const char* vertexData[] = {"position","color","texCoord",nullptr};
    GLuint program = renderer.CreateProgram(vertex,fragment,vertexData);
    VBO_GL VBO1;
    VBO_GL VBO2;
    float vertices[] = {
    -0.75f,  0.6f,  1, 0, 0,  0, 1,
    -0.95f, -0.4f,  0, 1, 0,  0, 0,
    -0.35f, -0.4f,  0, 0, 1,  1, 0
};
    size_t count = sizeof(vertices) / sizeof(vertices[0]);
    float vertices2[] = {
     0.75f,  0.6f,  1, 1, 0,  0, 1,
     0.35f, -0.4f,  0, 1, 1,  0, 0,
     0.95f, -0.4f,  1, 0, 1,  1, 0
};
    size_t count2 = sizeof(vertices2) / sizeof(vertices2[0]);
    VBO1.vertices = vertices;
    VBO1.count = count;
    VBO2.vertices = vertices2;
    VBO2.count = count2;
    VBO1.CreateVBO();
    VBO2.CreateVBO();
    VBO1.Add_Data();
    VBO2.Add_Data();
    // renderer.Program_VBO(VBO1, program,vertex_Text);
    // renderer.Program_VBO(VBO2, program,vertex_Text);
    renderer.SetBackgroundColor(0.0f,0.0f,0.1f,1.0f);
    bool running = true;
    while(running){
        SDL_Event ev;
        while (SDL_PollEvent(&ev))
        {
           if(ev.type == SDL_EVENT_QUIT){
            running = false;
           }
           if (ev.type == SDL_EVENT_GAMEPAD_BUTTON_DOWN)
            {
                if (ev.gbutton.button == SDL_GAMEPAD_BUTTON_BACK)
                {
                    running = false;
                }
            }

           if(ev.type == SDL_EVENT_WINDOW_RESIZED){
            SDL_GetWindowSize(window,&w,&h);
            renderer.SetViewport(w,h);
           }
           

        }



        for (size_t i = 0; i < VBO1.count; i+=7)
        {
            
            VBO1.vertices[i] += 0.0001f;
            VBO1.vertices[i+1] += 0.00005f;

        }
        VBO1.Bind();
        VBO1.Add_Data();
        renderer.Clear();

        VBO1.Bind();
        renderer.Program_VBO(VBO1, program, vertex_Text);
        renderer.DrawTriangle(VBO1.count / 7);

        VBO2.Bind();
        renderer.Program_VBO(VBO2, program, vertex_Text);
        renderer.DrawTriangle(VBO2.count / 7);

        renderer.Render();
        SDL_Delay(16);

    }

    renderer.Quit();
    SDL_DestroyWindow(window);
    return 0;
}