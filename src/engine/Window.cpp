#include "engine/Window.h"

#include <glad/gl.h>
#include <iostream>
#include <stdexcept>

namespace engine {

Window::SdlGuard::SdlGuard() {
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        throw std::runtime_error(std::string("SDL_Init selhal: ") + SDL_GetError());
    }
}

Window::SdlGuard::~SdlGuard() {
    SDL_Quit();
}

Window::Window(const std::string& title, int width, int height) {
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_DEPTH_SIZE, 24);

    m_window.reset(SDL_CreateWindow(title.c_str(), width, height, SDL_WINDOW_OPENGL));
    if (!m_window) {
        throw std::runtime_error(std::string("Nejde vytvorit okno: ") + SDL_GetError());
    }

    m_context.reset(SDL_GL_CreateContext(m_window.get()));
    if (!m_context) {
        throw std::runtime_error(std::string("Nejde vytvorit GL kontext: ") + SDL_GetError());
    }

    if (gladLoadGL((GLADloadfunc)SDL_GL_GetProcAddress) == 0) {
        throw std::runtime_error("gladLoadGL selhal");
    }

    std::cout << "OpenGL " << glGetString(GL_VERSION) << "\n";
    if (!SDL_GL_SetSwapInterval(1)) {
        SDL_Log("Vsync se nepodarilo zapnout: %s", SDL_GetError());
    }
}

void Window::pollEvents() {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_EVENT_QUIT) {
            m_shouldClose = true;
        }
        if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_ESCAPE) {
            m_shouldClose = true;
        }
        if (event.type == SDL_EVENT_MOUSE_MOTION) {
            std::cout << "mys: " << event.motion.xrel << ", " << event.motion.yrel << "\n";
        }
    }
}

void Window::swapBuffers() {
    SDL_GL_SwapWindow(m_window.get());
}

void Window::setTitle(const std::string& title) {
    SDL_SetWindowTitle(m_window.get(), title.c_str());
}

void Window::setRelativeMouseMode(bool enabled) {
    SDL_SetWindowRelativeMouseMode(m_window.get(), enabled);
}

} // namespace engine
