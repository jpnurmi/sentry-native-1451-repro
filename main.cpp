#include <cstdlib>

#include <SDL3/SDL.h>
#include <physfs.h>
#include <sentry.h>

static void run()
{
    // a dummy window to force SDL fully initialize
    SDL_Window* window = SDL_CreateWindow("#1451", 640, 480, 0);
    bool running = true;
    Uint64 deadline = SDL_GetTicks() + 2000;
    SDL_Event event;
    while (running && SDL_GetTicks() < deadline) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT)
                running = false;
        }
        SDL_Delay(16);
    }
    SDL_DestroyWindow(window);
}

int main(int, char** argv)
{
    sentry_options_t* options = sentry_options_new();
    sentry_options_set_dsn(options, "https://example@o0.ingest.sentry.io/0");
    sentry_options_set_debug(options, 1);
    sentry_init(options);

    std::atexit([] { sentry_close(); });
    std::atexit([] { SDL_Quit(); });
    std::atexit([] { PHYSFS_deinit(); });

    SDL_Init(SDL_INIT_GAMEPAD | SDL_INIT_VIDEO);
    PHYSFS_init(argv[0]);

    run();
}
