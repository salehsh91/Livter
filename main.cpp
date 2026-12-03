
#include <SDL3/SDL.h>
#include <SDL3/SDL_opengl.h>

#include <cstdio>
#include <cmath>

const char* DIGITS[10] =
{
    "111101101101111",
    "010110010010111",
    "111001111100111",
    "111001111001111",
    "101101111001001",
    "111100111001111",
    "111100111101111",
    "111001001001001",
    "111101111101111",
    "111101111001111"
};

void DrawDigit(int digit, float x, float y, float scale)
{
    const char* bitmap = DIGITS[digit];

    glBegin(GL_QUADS);

    for (int i = 0; i < 15; i++)
    {
        if (bitmap[i] != '1')
            continue;

        int row = i / 3;
        int col = i % 3;

        float px = x + col * scale;
        float py = y + row * scale;

        glVertex2f(px, py);
        glVertex2f(px + scale, py);
        glVertex2f(px + scale, py + scale);
        glVertex2f(px, py + scale);
    }

    glEnd();
}

void DrawFPS(float fps, int width, int height)
{
    char text[32];
    snprintf(text, sizeof(text), "%.0f", fps);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0, width, height, 0, -1, 1);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_DEPTH_TEST);

    glColor3f(0.1f, 1.0f, 0.2f);

    float scale = 7.0f;
    float x = 25.0f;
    float y = 25.0f;

    for (int i = 0; text[i]; i++)
    {
        if (text[i] >= '0' && text[i] <= '9')
        {
            DrawDigit(text[i] - '0', x, y, scale);
            x += scale * 4.0f;
        }
        else if (text[i] == '.')
        {
            x += scale * 2.0f;
        }
    }

    // FPS label indicator
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();

    glMatrixMode(GL_MODELVIEW);
    glPopMatrix();

    glEnable(GL_DEPTH_TEST);
}

void DrawCube()
{
    glBegin(GL_QUADS);

    glColor3f(1, 0, 0);
    glVertex3f(-1,-1, 1);
    glVertex3f( 1,-1, 1);
    glVertex3f( 1, 1, 1);
    glVertex3f(-1, 1, 1);

    glColor3f(0, 1, 0);
    glVertex3f(-1,-1,-1);
    glVertex3f(-1, 1,-1);
    glVertex3f( 1, 1,-1);
    glVertex3f( 1,-1,-1);

    glColor3f(0, 0, 1);
    glVertex3f(1,-1,-1);
    glVertex3f(1, 1,-1);
    glVertex3f(1, 1, 1);
    glVertex3f(1,-1, 1);

    glColor3f(1, 1, 0);
    glVertex3f(-1,-1,-1);
    glVertex3f(-1,-1, 1);
    glVertex3f(-1, 1, 1);
    glVertex3f(-1, 1,-1);

    glColor3f(1, 0, 1);
    glVertex3f(-1,1,-1);
    glVertex3f(-1,1, 1);
    glVertex3f( 1,1, 1);
    glVertex3f( 1,1,-1);

    glColor3f(0, 1, 1);
    glVertex3f(-1,-1,-1);
    glVertex3f( 1,-1,-1);
    glVertex3f( 1,-1, 1);
    glVertex3f(-1,-1, 1);

    glEnd();
}

void SetupProjection(int width, int height)
{
    if (height <= 0) height = 1;

    glViewport(0, 0, width, height);

    float aspect = (float)width / height;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    glFrustum(-aspect, aspect, -1, 1, 1, 100);

    glMatrixMode(GL_MODELVIEW);
}

int main()
{
    if (!SDL_Init(SDL_INIT_VIDEO))
        return -1;

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, 0);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

    SDL_Window* window = SDL_CreateWindow(
        "Livter",
        1920,
        1080,
        SDL_WINDOW_OPENGL | SDL_WINDOW_FULLSCREEN
    );

    if (!window)
    {
        printf("Window error: %s\n", SDL_GetError());
        SDL_Quit();
        return -1;
    }

    SDL_GLContext context = SDL_GL_CreateContext(window);

    if (!context)
    {
        printf("Context error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -1;
    }

    printf("OpenGL: %s\n", glGetString(GL_VERSION));
    printf("GPU: %s\n", glGetString(GL_RENDERER));

    // No VSync
    if (!SDL_GL_SetSwapInterval(0))
        printf("VSync disable warning: %s\n", SDL_GetError());

    int width, height;
    SDL_GetWindowSizeInPixels(window, &width, &height);

    SetupProjection(width, height);

    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);

    glClearColor(0.08f, 0.08f, 0.12f, 1);

    bool running = true;

    float angleX = 0;
    float angleY = 0;
    float fps = 0;

    Uint64 previous = SDL_GetPerformanceCounter();
    Uint64 frequency = SDL_GetPerformanceFrequency();

    Uint64 fpsStart = previous;
    int frames = 0;

    while (running)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                running = false;

            if (event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED)
            {
                SDL_GetWindowSizeInPixels(window, &width, &height);
                SetupProjection(width, height);
            }

            if (event.type == SDL_EVENT_KEY_DOWN &&
                event.key.key == SDLK_ESCAPE)
                running = false;
        }

        Uint64 now = SDL_GetPerformanceCounter();

        float dt = (float)(now - previous) / frequency;
        previous = now;

        if (dt > 0.1f)
            dt = 0.1f;

        angleX += 45.0f * dt;
        angleY += 65.0f * dt;

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        glTranslatef(0, 0, -6);
        glRotatef(angleX, 1, 0, 0);
        glRotatef(angleY, 0, 1, 0);

        DrawCube();

        // FPS counter
        frames++;

        Uint64 elapsed = now - fpsStart;

        if (elapsed >= frequency)
        {
            fps = frames * (double)frequency / elapsed;
            frames = 0;
            fpsStart = now;
        }

        DrawFPS(fps, width, height);

        SDL_GL_SwapWindow(window);
    }

    SDL_GL_DestroyContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
