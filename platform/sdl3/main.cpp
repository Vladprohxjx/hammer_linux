#include <SDL3/SDL.h>

#include <cstdio>

namespace
{
constexpr int kWindowWidth = 1280;
constexpr int kWindowHeight = 800;

void LogSdlError(const char *operation)
{
    std::fprintf(stderr, "%s: %s\n", operation, SDL_GetError());
}
} // namespace

int main(int, char **)
{
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS))
    {
        LogSdlError("SDL_Init failed");
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow(
        "Hammer Linux — SDL3 platform shell",
        kWindowWidth,
        kWindowHeight,
        SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY);

    if (window == nullptr)
    {
        LogSdlError("SDL_CreateWindow failed");
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, nullptr);
    if (renderer == nullptr)
    {
        LogSdlError("SDL_CreateRenderer failed");
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    bool running = true;
    while (running)
    {
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
            case SDL_EVENT_QUIT:
            case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
                running = false;
                break;

            default:
                // Input translation and editor dispatch will be added here.
                break;
            }
        }

        // Temporary clear pass: the Hammer viewport renderer is not wired in yet.
        SDL_SetRenderDrawColor(renderer, 36, 39, 43, 255);
        SDL_RenderClear(renderer);
        SDL_RenderPresent(renderer);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
