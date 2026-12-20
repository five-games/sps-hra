#include "engine/Window.h"
#include "engine/Shader.h"
#include <SDL3/SDL_main.h>
#include <exception>
#include <glad/gl.h>
#include <iostream>
#include <algorithm>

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

        engine::Shader a("assets/shaders/basic.vert", "assets/shaders/basic.frag");
        engine::Shader b = std::move(a);
        b.use();
        b.setMat4("uTransform", glm::mat4(1.0f));
        std::cout << "GL chyba: " << glGetError() << "\n";

        int frameCount = 0;
        Uint64 frameCountStart = SDL_GetTicks();

        Uint64 last = SDL_GetTicksNS();

        while (!window.shouldClose()) {
            frameCount = frameCount + 1;

            if (SDL_GetTicks() - frameCountStart >= 1000) {
                window.setTitle("sps-hra | FPS: " + std::to_string(frameCount));
                frameCount = 0;
                frameCountStart = SDL_GetTicks();
            }

            Uint64 now = SDL_GetTicksNS();
            double dt = (now - last) / 1'000'000'000.0;
            dt = std::min(dt, 0.1);
            last = now;

            processInput(window);
            update(static_cast<float>(dt));
            render(window);
        }
    } catch (const std::exception& e) {
        std::cerr << "Chyba: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
