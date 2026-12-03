
#include <SDL3/SDL.h>
#include <SDL3/SDL_opengles2.h>
#include <SDL3/SDL_main.h>

#include <cstdio>
#include <vector>
#include <cmath>

struct Vertex {
    float x, y, z;
    float r, g, b;
};

static const char* vertexShader = R"(
attribute vec3 aPos;
attribute vec3 aColor;

uniform float angleX;
uniform float angleY;
uniform vec2 resolution;
uniform int isUI;

varying vec3 color;

void main() {
    color = aColor;

    if (isUI == 1) {
        vec2 p = vec2(
            aPos.x / resolution.x * 2.0 - 1.0,
            1.0 - aPos.y / resolution.y * 2.0
        );
        gl_Position = vec4(p, 0.0, 1.0);
    } else {
        float cx = cos(angleX);
        float sx = sin(angleX);
        float cy = cos(angleY);
        float sy = sin(angleY);

        vec3 p = aPos;

        float y = p.y * cx - p.z * sx;
        float z = p.y * sx + p.z * cx;

        float x2 = p.x * cy + z * sy;
        float z2 = -p.x * sy + z * cy - 6.0;

        float aspect = resolution.x / resolution.y;

        gl_Position = vec4(
            x2 * 1.7320508 / aspect,
            y * 1.7320508,
            -1.002002 * z2 - 0.2002002,
            -z2
        );
    }
}
)";

static const char* fragmentShader = R"(
precision mediump float;
varying vec3 color;

void main() {
    gl_FragColor = vec4(color, 1.0);
}
)";

GLuint program;
GLint angleXLoc, angleYLoc, resolutionLoc, uiLoc;

GLuint compileShader(GLenum type, const char* source) {
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success) {
        char log[2048];
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        SDL_Log("Shader error: %s", log);
        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

bool initGraphics() {
    GLuint vs = compileShader(GL_VERTEX_SHADER, vertexShader);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, fragmentShader);

    if (!vs || !fs) return false;

    program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);

    glBindAttribLocation(program, 0, "aPos");
    glBindAttribLocation(program, 1, "aColor");

    glLinkProgram(program);

    glDeleteShader(vs);
    glDeleteShader(fs);

    GLint success;
    glGetProgramiv(program, GL_LINK_STATUS, &success);

    if (!success) {
        char log[2048];
        glGetProgramInfoLog(program, sizeof(log), nullptr, log);
        SDL_Log("Link error: %s", log);
        return false;
    }

    angleXLoc = glGetUniformLocation(program, "angleX");
    angleYLoc = glGetUniformLocation(program, "angleY");
    resolutionLoc = glGetUniformLocation(program, "resolution");
    uiLoc = glGetUniformLocation(program, "isUI");

    return true;
}

void addTriangle(std::vector<Vertex>& v,
                 Vertex a, Vertex b, Vertex c) {
    v.push_back(a);
    v.push_back(b);
    v.push_back(c);
}

void addFace(std::vector<Vertex>& v,
             float r, float g, float b,
             Vertex a, Vertex c, Vertex d, Vertex e) {

    a.r = c.r = d.r = e.r = r;
    a.g = c.g = d.g = e.g = g;
    a.b = c.b = d.b = e.b = b;

    addTriangle(v, a, c, d);
    addTriangle(v, a, d, e);
}

std::vector<Vertex> createCube() {
    std::vector<Vertex> v;

    addFace(v,1,0,0,
        {-1,-1,1},{1,-1,1},{1,1,1},{-1,1,1});

    addFace(v,0,1,0,
        {-1,-1,-1},{-1,1,-1},{1,1,-1},{1,-1,-1});

    addFace(v,0,0,1,
        {1,-1,-1},{1,1,-1},{1,1,1},{1,-1,1});

    addFace(v,1,1,0,
        {-1,-1,-1},{-1,-1,1},{-1,1,1},{-1,1,-1});

    addFace(v,1,0,1,
        {-1,1,-1},{-1,1,1},{1,1,1},{1,1,-1});

    addFace(v,0,1,1,
        {-1,-1,-1},{1,-1,-1},{1,-1,1},{-1,-1,1});

    return v;
}

void drawVertices(const std::vector<Vertex>& v) {
    if (v.empty()) return;

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
        sizeof(Vertex), &v[0].x);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE,
        sizeof(Vertex), &v[0].r);

    glEnableVertexAttribArray(0);
    glEnableVertexAttribArray(1);

    glDrawArrays(GL_TRIANGLES, 0, (GLsizei)v.size());
}

const char* digits[10] = {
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

void addQuad(std::vector<Vertex>& v, float x, float y, float s) {
    Vertex a = {x,y,0,0.1f,1,0.2f};
    Vertex b = {x+s,y,0,0.1f,1,0.2f};
    Vertex c = {x+s,y+s,0,0.1f,1,0.2f};
    Vertex d = {x,y+s,0,0.1f,1,0.2f};

    addTriangle(v,a,b,c);
    addTriangle(v,a,c,d);
}

void drawFPS(float fps) {
    char text[32];
    snprintf(text, sizeof(text), "%.0f", fps);

    std::vector<Vertex> v;

    float scale = 7;
    float x = 25;
    float y = 25;

    for (int i=0; text[i]; i++) {
        if (text[i] >= '0' && text[i] <= '9') {
            const char* bitmap = digits[text[i]-'0'];

            for (int j=0; j<15; j++) {
                if (bitmap[j] == '1') {
                    addQuad(v,
                        x+(j%3)*scale,
                        y+(j/3)*scale,
                        scale);
                }
            }

            x += scale*4;
        } else if (text[i] == '.') {
            addQuad(v,x,y+scale*4,scale);
            x += scale*2;
        }
    }

    glUniform1i(uiLoc,1);
    drawVertices(v);
}

int main(int argc, char* argv[]) {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL: %s",SDL_GetError());
        return -1;
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,
                        SDL_GL_CONTEXT_PROFILE_ES);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION,2);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION,0);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER,1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE,24);

    SDL_Window* window = SDL_CreateWindow(
        "Livter",
        1920,1080,
        SDL_WINDOW_OPENGL | SDL_WINDOW_FULLSCREEN
    );

    if (!window) {
        SDL_Log("Window: %s",SDL_GetError());
        SDL_Quit();
        return -1;
    }

    SDL_GLContext context = SDL_GL_CreateContext(window);

    if (!context) {
        SDL_Log("Context: %s",SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -1;
    }

    SDL_Log("OpenGL ES: %s",glGetString(GL_VERSION));
    SDL_Log("GPU: %s",glGetString(GL_RENDERER));

    SDL_GL_SetSwapInterval(0);

    if (!initGraphics()) {
        SDL_GL_DestroyContext(context);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -1;
    }

    int width=0, height=0;
    SDL_GetWindowSizeInPixels(window,&width,&height);

    glViewport(0,0,width,height);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LEQUAL);
    glClearColor(0.08f,0.08f,0.12f,1);

    std::vector<Vertex> cube = createCube();

    bool running=true;
    float angleX=0, angleY=0, fps=0;

    Uint64 frequency=SDL_GetPerformanceFrequency();
    Uint64 previous=SDL_GetPerformanceCounter();
    Uint64 fpsStart=previous;
    int frames=0;

    while (running) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type==SDL_EVENT_QUIT)
                running=false;

            if (event.type==SDL_EVENT_KEY_DOWN &&
                event.key.key==SDLK_ESCAPE)
                running=false;

            if (event.type==SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) {
                SDL_GetWindowSizeInPixels(window,&width,&height);
                glViewport(0,0,width,height);
            }
        }

        Uint64 now=SDL_GetPerformanceCounter();

        float dt=(float)(now-previous)/frequency;
        previous=now;

        if (dt>0.1f) dt=0.1f;

        angleX+=0.785398f*dt;
        angleY+=1.134464f*dt;

        glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
        glUseProgram(program);

        glUniform1f(angleXLoc,angleX);
        glUniform1f(angleYLoc,angleY);
        glUniform2f(resolutionLoc,(float)width,(float)height);
        glUniform1i(uiLoc,0);

        drawVertices(cube);

        frames++;
        Uint64 elapsed=now-fpsStart;

        if (elapsed>=frequency) {
            fps=frames*(double)frequency/elapsed;
            frames=0;
            fpsStart=now;
        }

        glDisable(GL_DEPTH_TEST);
        drawFPS(fps);
        glEnable(GL_DEPTH_TEST);

        SDL_GL_SwapWindow(window);
    }

    glDeleteProgram(program);
    SDL_GL_DestroyContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
