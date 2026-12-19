#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include <iostream>

int main() {
    bool done = false;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init selhal: %s", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("sps-hra", 640, 480, SDL_WINDOW_OPENGL);

    if (window == NULL) {
        SDL_LogError(SDL_LOG_CATEGORY_ERROR, "Could not create window: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    while (!done) {
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                done = true;
            }
        }

        // herni logika?
    }

    SDL_DestroyWindow(window);

    SDL_Quit();
    return 0;
}
