#include "engine/Window.h"

#include <SDL3/SDL_main.h>
#include <exception>
#include <glad/gl.h>
#include <iostream>

void processInput(engine::Window& window) {
    window.pollEvents();
}

void update(float dt) {
    //zatim nic - pohyb sveta
}

void  render (engine::Window& window) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    window.swapBuffers();
}

int main(int /*argc*/, char* /*argv*/[]) {
    try {
        engine::Window window("sps-hra", 640, 480);
        glClearColor(0.05f, 0.05f, 0.12f, 1.0f);

        while (!window.shouldClose()) {
            processInput(window);
            update(0.0f);
            render(window);
        }
    } catch (const std::exception& e) {
        std::cerr << "Chyba: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
