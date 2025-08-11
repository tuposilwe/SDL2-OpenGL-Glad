#include<iostream>
#include <SDL.h>
#include <glad/glad.h> // Include GLAD header

using namespace std;

SDL_Event event;
bool quit = false;

void EventHandler() {
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            quit = true;
        }
        else if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_RESIZED) {
            glViewport(0, 0, event.window.data1, event.window.data2);
        }
    }
}

void printSystemInfo() {
    std::cout << "OpenGL version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "GLSL version: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;
    std::cout << "Vendor: " << glGetString(GL_VENDOR) << std::endl;
    std::cout << "Renderer: " << glGetString(GL_RENDERER) << std::endl;
}


int main(int argc, char* argv[]) {
    // 1. Initialize SDL
    // sdl creation
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        cout << "SDL Initialization failed!"<<endl;
        return 1;
    }

    // 2. Set OpenGL attributes
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 5);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

    // 3. Create SDL Window with OpenGL support
    SDL_Window* window = SDL_CreateWindow(
        "SDL2 OpenGL",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        800,
        600,
        SDL_WINDOW_SHOWN| SDL_WINDOW_OPENGL);

    if (!window) {
        cout << "failed to create the window"<<endl;
        SDL_Quit();

        return 1;
    }

    // 4. Create OpenGL Context
    SDL_GLContext context = SDL_GL_CreateContext(window);
    if (!context) {
        cout << "Failed to create OpenGL context" << SDL_GetError() << endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // 5. Initialize GLAD
    if (!gladLoadGLLoader(SDL_GL_GetProcAddress)) {
        cout << "Failed to initialize GLAD" << endl;
        SDL_GL_DeleteContext(context);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    // Enable vsync
    SDL_GL_SetSwapInterval(1);

    // Print system information
    printSystemInfo();


    // Main rendering loop
    while (!quit) {
        // Event Handling
        EventHandler();

        // OpenGL rendering
        //glViewport(0, 0, 800, 600);  
       
        glClearColor(0.1f, 0.2f, 0.4f, 1.0f);  // Dark blue
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Your OpenGL drawing code would go here
        SDL_GL_SwapWindow(window);
    }

    // Cleanup
    SDL_GL_DeleteContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}