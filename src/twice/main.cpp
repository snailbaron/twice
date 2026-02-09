#include "sdl.hpp"
#include "time.hpp"

#include <SDL3/SDL_main.h>

int main(int argc, char* argv[])
{
    auto sdlInit = sdl::Init{SDL_INIT_AUDIO | SDL_INIT_VIDEO};

    auto window = sdl::Window{"window", 800, 600, 0};
    auto renderer = sdl::Renderer{window};

    auto timer = FrameTimer{60};
    for (;;) {
        bool done = false;
        for (SDL_Event e; !done && SDL_PollEvent(&e); ) {
            switch (e.type) {
                case SDL_EVENT_QUIT:
                    done = true;
                    break;
            }
        }
        if (done) {
            break;
        }

        if (size_t framesPassed = timer(); framesPassed > 0) {
            for (size_t i = 0; i < framesPassed; i++) {
                // TODO: update
            }

            // TODO: replace with rendering
            renderer.setDrawColor(30, 30, 30);
            renderer.clear();
            renderer.present();
        }
    }
}
