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

/* Use drawable coordinates for both the button and pointer hit testing. */
static bool button_rect(App *app, SDL_FRect *rect)
{
    int width, height;
    if (!SDL_GetRenderOutputSize(app->renderer, &width, &height)) return false;
    float w = width * 0.6f;
    float h = height * 0.3f;
    *rect = (SDL_FRect){ (width - w) / 2.0f, (height - h) / 2.0f, w, h };
    return true;
}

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
            &app->window, &app->renderer)) {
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
    bool pointer = (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN &&
                    event->button.button == SDL_BUTTON_LEFT &&
                    event->button.which != SDL_TOUCH_MOUSEID) ||
                   event->type == SDL_EVENT_FINGER_DOWN;
    if (pointer) {
        SDL_Event converted = *event;
        SDL_FRect button;
        if (SDL_ConvertEventToRenderCoordinates(app->renderer, &converted) &&
            button_rect(app, &button)) {
            SDL_FPoint point = converted.type == SDL_EVENT_FINGER_DOWN
                ? (SDL_FPoint){ converted.tfinger.x, converted.tfinger.y }
                : (SDL_FPoint){ converted.button.x, converted.button.y };
            if (SDL_PointInRectFloat(&point, &button)) increment(app);
        }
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
    SDL_FRect button;
    char label[32];
    SDL_snprintf(label, sizeof(label), "Color %u - Click / Space", app->counter.color_index);
    if (!button_rect(app, &button)) return SDL_APP_FAILURE;
    if (!SDL_SetRenderDrawColor(app->renderer, 22, 34, 48, 255) ||
        !SDL_RenderClear(app->renderer) ||
        !SDL_SetRenderDrawColor(app->renderer, color.r, color.g, color.b, 255) ||
        !SDL_RenderFillRect(app->renderer, &button) ||
        !SDL_SetRenderDrawColor(app->renderer, 22, 34, 48, 255) ||
        !SDL_RenderDebugText(app->renderer, button.x + 12, button.y + 12, label) ||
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
