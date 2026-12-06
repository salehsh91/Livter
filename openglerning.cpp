#include <SDL3/SDL.h>
#include <glad/glad.h>

int main()
{
    SDL_Init(SDL_INIT_VIDEO);

    SDL_GL_SetAttribute(
        SDL_GL_CONTEXT_MAJOR_VERSION, 2
    );

    SDL_GL_SetAttribute(
        SDL_GL_CONTEXT_MINOR_VERSION, 1
    );

    SDL_Window* window = SDL_CreateWindow(
        "OpenGL 2.1",
        800,
        600,
        SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE
    );

    SDL_GLContext context =
    SDL_GL_CreateContext(window);

    if (!context)
        return -1;

    if (!gladLoadGL())
        return -1;

    
    while (true)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                goto end;
        }

        glClearColor(1.0f, 0.0f, 0.0f, 1.0f);

        glClear(GL_COLOR_BUFFER_BIT);

        SDL_GL_SwapWindow(window);
    }

end:
    SDL_GL_DestroyContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}