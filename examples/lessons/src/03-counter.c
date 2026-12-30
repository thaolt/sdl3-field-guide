#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <stdbool.h>
#include <stdlib.h>

enum { CANVAS_WIDTH = 800, CANVAS_HEIGHT = 450 };

typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
    SDL_FRect button;
    int count;
    bool pressed;
} App;

static bool contains(const SDL_FRect *rect, float x, float y)
{
    return x >= rect->x && x < rect->x + rect->w &&
           y >= rect->y && y < rect->y + rect->h;
}

static bool draw(App *app)
{
    const SDL_Color button_color = app->pressed
        ? (SDL_Color){ 233, 196, 106, 255 }
        : (SDL_Color){ 42, 157, 143, 255 };

    if (!SDL_SetRenderDrawColor(app->renderer, 22, 34, 48, 255) ||
        !SDL_RenderClear(app->renderer) ||
        !SDL_SetRenderDrawColor(app->renderer, button_color.r, button_color.g,
                                button_color.b, button_color.a) ||
        !SDL_RenderFillRect(app->renderer, &app->button) ||
        !SDL_SetRenderDrawColor(app->renderer, 240, 244, 245, 255) ||
        !SDL_RenderDebugText(app->renderer, app->button.x + 64.0f,
                             app->button.y + 30.0f, "Add one") ||
        !SDL_RenderDebugTextFormat(app->renderer, 24.0f, 24.0f,
                                   "Count: %d  (Space adds, R resets)", app->count) ||
        !SDL_RenderPresent(app->renderer)) {
        return false;
    }
    return true;
}

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    App *app = calloc(1, sizeof(*app));
    if (!app) return SDL_APP_FAILURE;
    *appstate = app;
    app->button = (SDL_FRect){ 300.0f, 180.0f, 200.0f, 80.0f };

    if (!SDL_Init(SDL_INIT_VIDEO) ||
        !SDL_CreateWindowAndRenderer("Lesson 3 - Clickable counter",
                                     CANVAS_WIDTH, CANVAS_HEIGHT,
                                     SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY,
                                     &app->window, &app->renderer) ||
        !SDL_SetRenderLogicalPresentation(app->renderer, CANVAS_WIDTH, CANVAS_HEIGHT,
                                          SDL_LOGICAL_PRESENTATION_LETTERBOX)) {
        SDL_Log("Startup: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    App *app = appstate;
    if (!app) return SDL_APP_FAILURE;

    switch (event->type) {
        case SDL_EVENT_QUIT:
            return SDL_APP_SUCCESS;
        case SDL_EVENT_WINDOW_CLOSE_REQUESTED:
            if (event->window.windowID == SDL_GetWindowID(app->window)) {
                return SDL_APP_SUCCESS;
            }
            break;
        case SDL_EVENT_KEY_DOWN:
            if (event->key.key == SDLK_ESCAPE) return SDL_APP_SUCCESS;
            if (!event->key.repeat && event->key.key == SDLK_SPACE) ++app->count;
            if (!event->key.repeat && event->key.key == SDLK_R) app->count = 0;
            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
        case SDL_EVENT_MOUSE_BUTTON_UP:
            if (event->button.button != SDL_BUTTON_LEFT ||
                !SDL_ConvertEventToRenderCoordinates(app->renderer, event)) {
                break;
            }
            if (event->type == SDL_EVENT_MOUSE_BUTTON_DOWN) {
                app->pressed = contains(&app->button, event->button.x, event->button.y);
            } else {
                const bool click = app->pressed &&
                    contains(&app->button, event->button.x, event->button.y);
                app->pressed = false;
                if (click) ++app->count;
            }
            break;
        case SDL_EVENT_WINDOW_FOCUS_LOST:
            app->pressed = false;
            break;
        default:
            break;
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    App *app = appstate;
    if (!app || !draw(app)) {
        SDL_Log("Drawing frame: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    (void)result;
    App *app = appstate;
    if (!app) return;

    if (app->renderer) SDL_DestroyRenderer(app->renderer);
    if (app->window) SDL_DestroyWindow(app->window);
    free(app);
}
