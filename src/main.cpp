#include "engine/Shader.h"
#include "engine/Window.h"
#include <SDL3/SDL_main.h>
#include <algorithm>
#include <exception>
#include <glad/gl.h>
#include <iostream>

void addKey(std::string& text, const std::string& name) {
    if (!text.empty()) {
        text += "+";
    }
    text += name;
}

void processInput(engine::Window& window) {
    window.pollEvents();
    const bool* keys = SDL_GetKeyboardState(nullptr);

    std::string text;

    if (keys[SDL_SCANCODE_W]) { addKey(text, "W"); }
    if (keys[SDL_SCANCODE_A]) { addKey(text, "A"); }
    if (keys[SDL_SCANCODE_S]) { addKey(text, "S"); }
    if (keys[SDL_SCANCODE_D]) { addKey(text, "D"); }

    static std::string previousText;
    if (text != previousText) {
        if (text.empty() && previousText != "none") {
            std::cout << "(none)\n";
        } else {
            std::cout << text << "\n";
        }
        previousText = text;
    }
}

void update(float dt) {
    // zatim nic - pohyb sveta
}

void render(engine::Window& window) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    window.swapBuffers();
}

int main(int /*argc*/, char* /*argv*/[]) {
    try {
        engine::Window window("sps-hra", 640, 480);
        window.setRelativeMouseMode(true);
        glClearColor(0.05f, 0.05f, 0.12f, 1.0f);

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
