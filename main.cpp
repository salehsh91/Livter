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
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "matrix.hpp"



int main(int argc, char* argv[]){
    Shaders vertex_Text;
    vertex_Text.GL2_1 = R"(
attribute vec3 position;
attribute vec3 color;
attribute vec2 texCoord;

uniform mat4 MVP;

varying vec3 vertexColor;
varying vec2 UV;

void main()
{
    gl_Position = MVP * vec4(position, 1.0);

    vertexColor = color;
    UV = texCoord;
}
    )";
    vertex_Text.GLES2 = R"(
precision mediump float;

attribute vec3 position;
attribute vec3 color;
attribute vec2 texCoord;

uniform mat4 MVP;

varying vec3 vertexColor;
varying vec2 UV;

void main()
{
    gl_Position = MVP * vec4(position, 1.0);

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
    fragment_Text.GLES2 = R"(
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
        // Front (Z+)
        -0.5f,-0.5f, 0.5f,  1,0,0,  0,0,
        0.5f,-0.5f, 0.5f,  1,0,0,  1,0,
        0.5f, 0.5f, 0.5f,  1,0,0,  1,1,

        -0.5f,-0.5f, 0.5f,  1,0,0,  0,0,
        0.5f, 0.5f, 0.5f,  1,0,0,  1,1,
        -0.5f, 0.5f, 0.5f,  1,0,0,  0,1,

        // Back (Z-)
        -0.5f,-0.5f,-0.5f,  0,1,0,  0,0,
        -0.5f, 0.5f,-0.5f,  0,1,0,  0,1,
        0.5f, 0.5f,-0.5f,  0,1,0,  1,1,

        -0.5f,-0.5f,-0.5f,  0,1,0,  0,0,
        0.5f, 0.5f,-0.5f,  0,1,0,  1,1,
        0.5f,-0.5f,-0.5f,  0,1,0,  1,0,

        // Top (Y+)
        -0.5f,0.5f,-0.5f,  0,0,1,  0,0,
        -0.5f,0.5f, 0.5f,  0,0,1,  0,1,
        0.5f,0.5f, 0.5f,  0,0,1,  1,1,

        -0.5f,0.5f,-0.5f,  0,0,1,  0,0,
        0.5f,0.5f, 0.5f,  0,0,1,  1,1,
        0.5f,0.5f,-0.5f,  0,0,1,  1,0,

        // Bottom (Y-)
        -0.5f,-0.5f,-0.5f,  1,1,0,  0,0,
        0.5f,-0.5f, 0.5f,  1,1,0,  1,1,
        -0.5f,-0.5f, 0.5f,  1,1,0,  0,1,

        -0.5f,-0.5f,-0.5f,  1,1,0,  0,0,
        0.5f,-0.5f,-0.5f,  1,1,0,  1,0,
        0.5f,-0.5f, 0.5f,  1,1,0,  1,1,

        // Right (X+)
        0.5f,-0.5f,-0.5f,  1,0,1,  0,0,
        0.5f, 0.5f,-0.5f,  1,0,1,  0,1,
        0.5f, 0.5f, 0.5f,  1,0,1,  1,1,

        0.5f,-0.5f,-0.5f,  1,0,1,  0,0,
        0.5f, 0.5f, 0.5f,  1,0,1,  1,1,
        0.5f,-0.5f, 0.5f,  1,0,1,  1,0,

        // Left (X-)
        -0.5f,-0.5f,-0.5f,  0,1,1,  0,0,
        -0.5f,-0.5f, 0.5f,  0,1,1,  1,0,
        -0.5f, 0.5f, 0.5f,  0,1,1,  1,1,

        -0.5f,-0.5f,-0.5f,  0,1,1,  0,0,
        -0.5f, 0.5f, 0.5f,  0,1,1,  1,1,
        -0.5f, 0.5f,-0.5f,  0,1,1,  0,1
    };
    size_t count = (sizeof(vertices) / sizeof(vertices[0])) / 8;
    VBO1.vertices = vertices;
    VBO1.count = count;
    VBO1.ras = 8;
    VBO1.CreateVBO();
    VBO1.Add_Data();
    Camera cam;
    Model Model_1;
    Model_1.SetModel(glm::vec3(0.0f, 0.0f, -5.0f),glm::vec3(45.0f, 45.0f, 1.0f),glm::vec3(1.0f));
    Model_1.UpdateModel();
    cam.SetProjection(w,h);
    cam.SetView();
    // glm::mat4 View = glm::lookAt(
    //     glm::vec3(0.0f, 0.0f, 5.0f),  // Camera Position
    //     glm::vec3(0.0f, 0.0f, 0.0f),  // Target
    //     glm::vec3(0.0f, 1.0f, 0.0f)   // Up
    // );

    // glm::mat4 Projection = glm::perspective(
    //     glm::radians(60.0f),
    //     (float)w / (float)h,
    //     0.1f,
    //     100.0f
    // );
    glm::mat4 MVP = cam.GetMVP(Model_1);
    GLint location = renderer.GetLocationUniform(program,"MVP");
    renderer.MatrixToGPU(program,location,MVP);
    renderer.SetBackgroundColor(0.0f,0.0f,0.1f,1.0f);
    bool running = true;
    float x = 1.0f;
    float y = 1.0f;
    float z = 1.0f;
    float angle[3] = {0.0f,0.0f,0.0f};
    while(running){
        SDL_Event ev;
        while (SDL_PollEvent(&ev))
        {
           if(ev.type == SDL_EVENT_QUIT){
            running = false;
           }

           if(ev.type == SDL_EVENT_WINDOW_RESIZED){
            SDL_GetWindowSize(window,&w,&h);
            renderer.SetViewport(w,h);
            cam.SetProjection(w,h);
           }

           if (ev.type == SDL_EVENT_KEY_DOWN)
            {
                if (ev.key.key == SDLK_RETURN)
                {
                    x+=0.2f;
                }
                else if (ev.key.key == SDLK_ESCAPE)
                {
                    running = false;
                }
                else if (ev.key.key == SDLK_UP)
                {
                    angle[1] += 5.0f;
                }
                else if (ev.key.key == SDLK_DOWN)
                {
                    running = false;

                }
                else if (ev.key.key == SDLK_LEFT)
                {
                    angle[0] += 5.0f;
                }
                else if (ev.key.key == SDLK_RIGHT)
                {
                    angle[2] += 5.0f;
                }
            }
           
        }

        const bool* keys = SDL_GetKeyboardState(nullptr);

        if (keys[SDL_SCANCODE_X] && keys[SDL_SCANCODE_1])
        {
            x += 0.1f;
        }else if(keys[SDL_SCANCODE_X] && keys[SDL_SCANCODE_2]){
            x -= 0.1f;
        }

        if (keys[SDL_SCANCODE_Y] && keys[SDL_SCANCODE_1])
        {
            y += 0.1f;
        }else if(keys[SDL_SCANCODE_Y] && keys[SDL_SCANCODE_2]){
            y -= 0.1f;
        }

        if (keys[SDL_SCANCODE_Z] && keys[SDL_SCANCODE_1])
        {
            z += 0.1f;
        }else if(keys[SDL_SCANCODE_Z] && keys[SDL_SCANCODE_2]){
            z -= 0.1f;
        }

        if(keys[SDL_SCANCODE_X] && keys[SDL_SCANCODE_3]){
            angle[0]+= 0.05f;
        }else if(keys[SDL_SCANCODE_X] && keys[SDL_SCANCODE_4]){
            angle[0]-= 0.05f;
        }

        if(keys[SDL_SCANCODE_Y] && keys[SDL_SCANCODE_3]){
            angle[1]+= 0.05;
        }else if(keys[SDL_SCANCODE_Y] && keys[SDL_SCANCODE_4]){
            angle[1]-= 0.05f;
        }

        if(keys[SDL_SCANCODE_Z] && keys[SDL_SCANCODE_3]){
            angle[2]+= 0.05f;
        }else if(keys[SDL_SCANCODE_Z] && keys[SDL_SCANCODE_4]){
            angle[2]-= 0.05f;
        }



        



        Model_1.ResetModel();
        Model_1.SetModel_scale(glm::vec3(x,y,z));
        Model_1.SetModel_rotate(glm::vec3(angle[0],angle[1],angle[2]));
        Model_1.UpdateModel();
        glm::mat4 MVP = cam.GetMVP(Model_1);
        renderer.MatrixToGPU(program,location,MVP);





        renderer.Clear();

        VBO1.Bind();
        renderer.Program_VBO(VBO1, program, vertex_Text);
        renderer.DrawTriangle(VBO1.count);


        renderer.Render();
        SDL_Delay(16);

    }

    renderer.Quit();
    SDL_DestroyWindow(window);
    return 0;
}