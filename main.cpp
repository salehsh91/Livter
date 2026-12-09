#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "Renderer/Backends/GLES2.hpp"

int main(int argc, char* argv[]){
    const char* vertex_Text = R"(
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

    const char* fragment_Text = R"(
precision mediump float;

varying vec3 vertexColor;
varying vec2 UV;

void main()
{
    gl_FragColor = vec4(vertexColor, 1.0);
}
    )";
    OpenGLES2 GL2 = OpenGLES2();
    if (!SDL_Init(SDL_INIT_VIDEO)){return 0;}
    GL2.Init_to_SDL();
    SDL_Window* window = SDL_CreateWindow("test",800,600,SDL_WINDOW_OPENGL|SDL_WINDOW_RESIZABLE);
    SDL_GLContext context = GL2.CreateContext(window);
    if (!context){SDL_Log("Context error: %s", SDL_GetError());SDL_DestroyWindow(window);SDL_Quit();return 1;}
    GL2.SetViewport(800, 600);
    GLuint vertex = GL2.CreateShader(vertex_Text);
    GLuint fragment = GL2.CreateShader(fragment_Text,"f");
    const char* vertexData[] = {"position","color","texCoord",nullptr};
    GLuint program = GL2.CreateProgram(vertex,fragment,vertexData);
    GLuint VBO = GL2.CreateVBO();
    float vertices[] = {
     0.0f,  0.5f, 1, 0, 0, 0.5f, 1,
    -0.5f, -0.5f, 0, 1, 0, 0.0f, 0,
     0.5f, -0.5f, 0, 0, 1, 1.0f, 0
    };
    size_t count = sizeof(vertices) / sizeof(vertices[0]);
    GL2.vertice(VBO,vertices,count);
    GL2.BringVBOtoShader(VBO, program,vertex_Text);
    GL2.SetBackgroundColor(0.0f,0.0f,0.1f,1.0f);
    bool running = true;
    while(running){
        SDL_Event ev;
        while (SDL_PollEvent(&ev))
        {
           if(ev.type == SDL_EVENT_QUIT){
            running = false;
           }
           

        }
        GL2.Clear();
        GL2.DrawTriangle(count/7);
        GL2.Render();
        SDL_Delay(16);
    }

    GL2.Quit();
    SDL_DestroyWindow(window);
    return 0;
}