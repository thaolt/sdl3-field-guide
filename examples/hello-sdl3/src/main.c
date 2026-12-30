#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <stdbool.h>
#include <stddef.h>

static const SDL_Color colors[] = {
    { 230, 111,  81, 255 },
    {  42, 157, 143, 255 },
    { 233, 196, 106, 255 },
};

static size_t color_index;

static void next_color(void)
{
    color_index = (color_index + 1) % (sizeof(colors) / sizeof(colors[0]));
}

static void log_error(const char *operation)
{
    SDL_Log("%s failed: %s", operation, SDL_GetError());
}

int main(int argc, char **argv)
{
    (void)argc;
    (void)argv;

    if (!SDL_Init(SDL_INIT_VIDEO)) {
        log_error("SDL_Init");
        return 1;
    }

    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    if (!SDL_CreateWindowAndRenderer("SDL3 Field Guide - Hello Window",
                                     720, 440,
                                     SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY,
                                     &window, &renderer)) {
        log_error("SDL_CreateWindowAndRenderer");
        if (renderer) SDL_DestroyRenderer(renderer);
        if (window) SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    bool running = true;
    int exit_code = 0;
    SDL_Event event;
    while (running) {
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_EVENT_QUIT:
                    running = false;
                    break;
                case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
                    if (event.window.windowID == SDL_GetWindowID(window)) {
                        running = false;
                    }
                    break;
                case SDL_EVENT_KEY_DOWN:
                    if (event.key.key == SDLK_ESCAPE) {
                        running = false;
                    } else if (event.key.key == SDLK_SPACE) {
                        next_color();
                    }
                    break;
                case SDL_EVENT_MOUSE_BUTTON_DOWN:
                    if (event.button.button == SDL_BUTTON_LEFT) {
                        next_color();
                    }
                    break;
                default:
                    break;
            }
        }

        if (!running) break;

        int output_width = 0;
        int output_height = 0;
        if (!SDL_GetRenderOutputSize(renderer, &output_width, &output_height)) {
            log_error("SDL_GetRenderOutputSize");
            exit_code = 1;
            break;
        }

        const SDL_Color color = colors[color_index];
        const SDL_FRect panel = {
            output_width * 0.2f,
            output_height * 0.2f,
            output_width * 0.6f,
            output_height * 0.6f,
        };
        if (!SDL_SetRenderDrawColor(renderer, 22, 34, 48, 255) ||
            !SDL_RenderClear(renderer) ||
            !SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a) ||
            !SDL_RenderFillRect(renderer, &panel) ||
            !SDL_RenderPresent(renderer)) {
            log_error("Rendering");
            exit_code = 1;
            break;
        }

        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return exit_code;
}
