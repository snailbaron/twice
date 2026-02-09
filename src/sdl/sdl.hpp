#pragma once

#include <SDL3/SDL.h>

#include <exception>
#include <memory>
#include <source_location>
#include <string>

namespace sdl {

class Error : public std::exception {
public:
    explicit Error(std::source_location sl = std::source_location::current());

    const char* what() const noexcept override;

private:
    std::string _message;
};

class Init {
public:
    explicit Init(SDL_InitFlags flags);
    ~Init();

    Init(const Init&) = delete;
    Init& operator=(const Init&) = delete;

    Init(Init&&) noexcept = delete;
    Init& operator=(Init&&) noexcept = delete;
};

class Window {
public:
    Window(const std::string& title, int w, int h, SDL_WindowFlags flags);

private:
    friend class Renderer;

    std::unique_ptr<SDL_Window, void (*)(SDL_Window*)> _ptr{
        nullptr, SDL_DestroyWindow};
};

class Renderer {
public:
    explicit Renderer(Window& window);
    Renderer(Window& window, const std::string& name);

    void clear();
    void setDrawColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255);
    void present();

private:
    std::unique_ptr<SDL_Renderer, void (*)(SDL_Renderer*)> _ptr{
        nullptr, SDL_DestroyRenderer};
};

} // namespace sdl
