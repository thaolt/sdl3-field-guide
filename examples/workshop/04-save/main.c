#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "model.h"
#include "storage.h"

enum { WIDTH = 800, HEIGHT = 450 };
typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
    Counter counter;
} App;

static const SDL_FRect button = { 250, 160, 300, 130 };

static void increment(App *app)
{
    counter_next(&app->counter);
    if (!settings_save(&app->counter)) SDL_Log("Save: %s", SDL_GetError());
}

SDL_AppResult SDL_AppInit(void **state, int argc, char **argv)
{
    (void)argc;
    (void)argv;
    App *app = SDL_calloc(1, sizeof(*app));
    if (!app) return SDL_APP_FAILURE;
    *state = app;
    if (!SDL_Init(SDL_INIT_VIDEO) ||
        !SDL_CreateWindowAndRenderer("Color Counter", WIDTH, HEIGHT,
            SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY,
            &app->window, &app->renderer) ||
        !SDL_SetRenderLogicalPresentation(app->renderer, WIDTH, HEIGHT,
                                          SDL_LOGICAL_PRESENTATION_LETTERBOX)) {
        SDL_Log("Startup: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    settings_load(&app->counter);
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *state, SDL_Event *event)
{
    App *app = state;
    if (event->type == SDL_EVENT_QUIT ||
        event->type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) return SDL_APP_SUCCESS;
    if (event->type == SDL_EVENT_KEY_DOWN && !event->key.repeat) {
        if (event->key.key == SDLK_ESCAPE) return SDL_APP_SUCCESS;
        if (event->key.key == SDLK_SPACE) increment(app);
    }
    if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN &&
        event->button.button == SDL_BUTTON_LEFT) {
        SDL_Event converted = *event;
        if (SDL_ConvertEventToRenderCoordinates(app->renderer, &converted) &&
            SDL_PointInRectFloat(&(SDL_FPoint){ converted.button.x, converted.button.y },
                                 &button))
            increment(app);
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *state)
{
    App *app = state;
    const SDL_Color colors[] = {
        { 230, 111, 81, 255 }, { 42, 157, 143, 255 }, { 233, 196, 106, 255 }
    };
    SDL_Color color = colors[app->counter.color_index];
    if (!SDL_SetRenderDrawColor(app->renderer, 22, 34, 48, 255) ||
        !SDL_RenderClear(app->renderer) ||
        !SDL_SetRenderDrawColor(app->renderer, color.r, color.g, color.b, 255) ||
        !SDL_RenderFillRect(app->renderer, &button) ||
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
