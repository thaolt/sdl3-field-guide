#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
} App;

SDL_AppResult SDL_AppInit(void **state, int argc, char **argv)
{
    (void)argc;
    (void)argv;
    App *app = SDL_calloc(1, sizeof(*app));
    if (!app) return SDL_APP_FAILURE;
    *state = app;
    if (!SDL_Init(SDL_INIT_VIDEO) ||
        !SDL_CreateWindowAndRenderer("Color Counter", 800, 450,
            SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY,
            &app->window, &app->renderer)) {
        SDL_Log("Startup: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *state, SDL_Event *event)
{
    (void)state;
    if (event->type == SDL_EVENT_QUIT ||
        event->type == SDL_EVENT_WINDOW_CLOSE_REQUESTED ||
        (event->type == SDL_EVENT_KEY_DOWN && event->key.key == SDLK_ESCAPE))
        return SDL_APP_SUCCESS;
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *state)
{
    App *app = state;
    SDL_FRect panel = { 100, 100, 200, 100 };
    if (!SDL_SetRenderDrawColor(app->renderer, 22, 34, 48, 255) ||
        !SDL_RenderClear(app->renderer) ||
        !SDL_SetRenderDrawColor(app->renderer, 230, 111, 81, 255) ||
        !SDL_RenderFillRect(app->renderer, &panel) ||
        !SDL_RenderPresent(app->renderer)) {
        SDL_Log("Drawing: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *state, SDL_AppResult result)
{
    (void)result;
    App *app = state;
    if (!app) return;
    if (app->renderer) SDL_DestroyRenderer(app->renderer);
    if (app->window) SDL_DestroyWindow(app->window);
    SDL_free(app);
}
