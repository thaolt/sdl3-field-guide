#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <stdbool.h>
#include <stdlib.h>

enum { CANVAS_WIDTH = 800, CANVAS_HEIGHT = 450, SQUARE_SIZE = 40 };

typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
    float x;
    bool left;
    bool right;
    Uint64 last_tick;
} App;

static bool draw(App *app)
{
    const SDL_FRect square = {
        app->x,
        (CANVAS_HEIGHT - SQUARE_SIZE) / 2.0f,
        SQUARE_SIZE,
        SQUARE_SIZE,
    };
    return SDL_SetRenderDrawColor(app->renderer, 22, 34, 48, 255) &&
           SDL_RenderClear(app->renderer) &&
           SDL_SetRenderDrawColor(app->renderer, 42, 157, 143, 255) &&
           SDL_RenderFillRect(app->renderer, &square) &&
           SDL_RenderPresent(app->renderer);
}

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    App *app = calloc(1, sizeof(*app));
    if (!app) return SDL_APP_FAILURE;
    *appstate = app;
    app->x = 40.0f;

    if (!SDL_Init(SDL_INIT_VIDEO) ||
        !SDL_CreateWindowAndRenderer("Lesson 2 - Move the square",
                                     CANVAS_WIDTH, CANVAS_HEIGHT,
                                     SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY,
                                     &app->window, &app->renderer) ||
        !SDL_SetRenderLogicalPresentation(app->renderer, CANVAS_WIDTH, CANVAS_HEIGHT,
                                          SDL_LOGICAL_PRESENTATION_LETTERBOX)) {
        SDL_Log("Startup: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    app->last_tick = SDL_GetTicksNS();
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
            if (!event->key.repeat) {
                if (event->key.key == SDLK_LEFT) app->left = true;
                if (event->key.key == SDLK_RIGHT) app->right = true;
            }
            break;
        case SDL_EVENT_KEY_UP:
            if (event->key.key == SDLK_LEFT) app->left = false;
            if (event->key.key == SDLK_RIGHT) app->right = false;
            break;
        case SDL_EVENT_WINDOW_FOCUS_LOST:
            app->left = false;
            app->right = false;
            app->last_tick = SDL_GetTicksNS();
            break;
        default:
            break;
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    App *app = appstate;
    if (!app || !app->renderer) return SDL_APP_FAILURE;

    const Uint64 now = SDL_GetTicksNS();
    double elapsed = (double)(now - app->last_tick) / 1000000000.0;
    app->last_tick = now;
    if (elapsed > 0.1) elapsed = 0.1;

    const int direction = (app->right ? 1 : 0) - (app->left ? 1 : 0);
    app->x += (float)(direction * 240.0 * elapsed);
    if (app->x < 0.0f) app->x = 0.0f;
    if (app->x > CANVAS_WIDTH - SQUARE_SIZE) app->x = CANVAS_WIDTH - SQUARE_SIZE;

    if (!draw(app)) {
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
