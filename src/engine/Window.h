#pragma once

#include <SDL3/SDL.h>
#include <memory>
#include <string>

namespace engine {

class Window {
public:
    Window(const std::string& title, int width, int height);

    void pollEvents();
    void swapBuffers();
    void setTitle(const std::string& title);
    void setRelativeMouseMode(bool enabled);
    bool shouldClose() const { return m_shouldClose; }

private:
    struct SdlGuard {
        SdlGuard();
        ~SdlGuard();
        SdlGuard(const SdlGuard&) = delete;
        SdlGuard& operator=(const SdlGuard&) = delete;
    };
    struct WindowDeleter {
        void operator()(SDL_Window* window) const { SDL_DestroyWindow(window); }
    };
    struct ContextDeleter {
        void operator()(SDL_GLContext context) const { SDL_GL_DestroyContext(context); }
    };

    SdlGuard m_sdl;
    std::unique_ptr<SDL_Window, WindowDeleter> m_window;
    std::unique_ptr<SDL_GLContextState, ContextDeleter> m_context;
    bool m_shouldClose = false;
};

} // namespace engine
