#include "app.h"

#include "palette_model.h"

#include <stdlib.h>

enum { CANVAS_WIDTH = 800, CANVAS_HEIGHT = 450 };

struct App {
    SDL_Window *window;
    SDL_Renderer *renderer;
    PaletteModel palette;
};

static const SDL_Color colors[PALETTE_MODEL_COLOR_COUNT] = {
    { 230, 111,  81, 255 },
    {  42, 157, 143, 255 },
    { 233, 196, 106, 255 },
};

_Static_assert(sizeof(colors) / sizeof(colors[0]) == PALETTE_MODEL_COLOR_COUNT,
               "palette model and rendered colors must match");

static void next_color(App *app)
{
    palette_model_advance(&app->palette);
}

App *app_create(void)
{
    App *app = calloc(1, sizeof(*app));
    if (!app) {
        SDL_Log("Could not allocate app state");
        return NULL;
    }
    palette_model_init(&app->palette);

    SDL_SetAppMetadata("Portable Make Demo", "1.0", "org.example.portablemake");
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        SDL_Log("SDL_Init: %s", SDL_GetError());
        free(app);
        return NULL;
    }

    if (!SDL_CreateWindowAndRenderer("Portable SDL3 Make Demo",
                                     CANVAS_WIDTH, CANVAS_HEIGHT,
                                     SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY,
                                     &app->window, &app->renderer) ||
        !SDL_SetRenderLogicalPresentation(app->renderer,
                                          CANVAS_WIDTH, CANVAS_HEIGHT,
                                          SDL_LOGICAL_PRESENTATION_LETTERBOX)) {
        SDL_Log("Window or renderer setup: %s", SDL_GetError());
        app_destroy(app);
        return NULL;
    }

    return app;
}

void app_destroy(App *app)
{
    if (!app) return;
    if (app->renderer) SDL_DestroyRenderer(app->renderer);
    if (app->window) SDL_DestroyWindow(app->window);
    free(app);
}

SDL_AppResult app_handle_event(App *app, const SDL_Event *event)
{
    if (!app || !event) return SDL_APP_FAILURE;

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
            if (!event->key.repeat && event->key.key == SDLK_SPACE) {
                next_color(app);
            }
            break;
        case SDL_EVENT_MOUSE_BUTTON_UP:
            if (event->button.windowID == SDL_GetWindowID(app->window) &&
                event->button.button == SDL_BUTTON_LEFT) {
                next_color(app);
            }
            break;
        default:
            break;
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult app_iterate(App *app)
{
    if (!app || !app->renderer) return SDL_APP_FAILURE;

    const SDL_FRect panel = {
        (CANVAS_WIDTH - 280.0f) / 2.0f,
        (CANVAS_HEIGHT - 140.0f) / 2.0f,
        280.0f,
        140.0f,
    };
    const SDL_Color color =
        colors[palette_model_get_color_index(&app->palette)];

    if (!SDL_SetRenderDrawColor(app->renderer, 22, 34, 48, 255) ||
        !SDL_RenderClear(app->renderer) ||
        !SDL_SetRenderDrawColor(app->renderer, color.r, color.g, color.b, color.a) ||
        !SDL_RenderFillRect(app->renderer, &panel) ||
        !SDL_SetRenderDrawColor(app->renderer, 240, 244, 245, 255) ||
        !SDL_RenderDebugText(app->renderer, 24.0f, 24.0f,
                             "Press Space or click to change color") ||
        !SDL_RenderPresent(app->renderer)) {
        SDL_Log("Drawing frame: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    return SDL_APP_CONTINUE;
}
