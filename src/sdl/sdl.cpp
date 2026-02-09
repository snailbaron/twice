#include "sdl.hpp"

#include <format>
#include <mutex>
#include <stdexcept>

namespace sdl {

namespace {

std::mutex _initMutex;
bool _initialized = false;

void check(
    bool returnValue, std::source_location sl = std::source_location::current())
{
    if (!returnValue) {
        throw Error{sl};
    }
}

template <class T>
T* check(T* ptr, std::source_location sl = std::source_location::current())
{
    if (ptr == nullptr) {
        throw Error{sl};
    }
    return ptr;
}

} // namespace

Error::Error(std::source_location sl)
    : _message(
          std::format(
              "{}:{}:{} ({}): {}",
              sl.file_name(),
              sl.line(),
              sl.column(),
              sl.function_name(),
              SDL_GetError()))
{ }

const char* Error::what() const noexcept
{
    return _message.c_str();
}

Init::Init(SDL_InitFlags flags)
{
    auto lock = std::lock_guard{_initMutex};
    if (_initialized) {
        throw std::runtime_error{"sdl::Init initialized twice"};
    }
    check(SDL_Init(flags));
    _initialized = true;
}

Init::~Init()
{
    auto lock = std::lock_guard{_initMutex};
    SDL_Quit();
    _initialized = false;
}

Window::Window(const std::string& title, int w, int h, SDL_WindowFlags flags)
{
    _ptr.reset(check(SDL_CreateWindow(title.c_str(), w, h, flags)));
}

Renderer::Renderer(Window& window)
{
    _ptr.reset(check(SDL_CreateRenderer(window._ptr.get(), nullptr)));
}

Renderer::Renderer(Window& window, const std::string& name)
{
    _ptr.reset(check(SDL_CreateRenderer(window._ptr.get(), name.c_str())));
}

void Renderer::clear()
{
    check(SDL_RenderClear(_ptr.get()));
}

void Renderer::setDrawColor(uint8_t r, uint8_t g, uint8_t b, uint8_t a)
{
    check(SDL_SetRenderDrawColor(_ptr.get(), r, g, b, a));
}

void Renderer::present()
{
    check(SDL_RenderPresent(_ptr.get()));
}

} // namespace sdl
