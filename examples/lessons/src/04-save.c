#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <errno.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { CANVAS_WIDTH = 800, CANVAS_HEIGHT = 450, MAX_COUNT = 999999 };

typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
    char *save_path;
    int count;
} App;

static void load_count(App *app)
{
    FILE *file = fopen(app->save_path, "r");
    if (!file) return;

    int saved = 0;
    if (fscanf(file, "%d", &saved) == 1 && saved >= 0 && saved <= MAX_COUNT) {
        app->count = saved;
    }
    if (fclose(file) != 0) SDL_Log("Could not close the save file");
}

static void save_count(const App *app)
{
    FILE *file = fopen(app->save_path, "w");
    if (!file) {
        SDL_Log("Could not open '%s': %s", app->save_path, strerror(errno));
        return;
    }

    bool ok = fprintf(file, "%d\n", app->count) >= 0;
    if (fclose(file) != 0) ok = false;
    if (!ok) SDL_Log("Could not write '%s'", app->save_path);
}

static bool draw(App *app)
{
    return SDL_SetRenderDrawColor(app->renderer, 22, 34, 48, 255) &&
           SDL_RenderClear(app->renderer) &&
           SDL_SetRenderDrawColor(app->renderer, 240, 244, 245, 255) &&
           SDL_RenderDebugTextFormat(app->renderer, 24.0f, 24.0f, "Saved count: %d", app->count) &&
           SDL_RenderDebugText(app->renderer, 24.0f, 56.0f, "Space adds one. R resets. Close and reopen to check the save.") &&
           SDL_RenderPresent(app->renderer);
}

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    App *app = calloc(1, sizeof(*app));
    if (!app) return SDL_APP_FAILURE;
    *appstate = app;

    char *pref_path = SDL_GetPrefPath("Example", "SDL3FieldGuideLessons");
    if (!pref_path) {
        SDL_Log("SDL_GetPrefPath: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    const int path_length = SDL_asprintf(&app->save_path, "%scount.txt", pref_path);
    SDL_free(pref_path);
    if (path_length < 0 || !app->save_path) {
        SDL_Log("Could not create the save path");
        return SDL_APP_FAILURE;
    }
    load_count(app);

    if (!SDL_Init(SDL_INIT_VIDEO) ||
        !SDL_CreateWindowAndRenderer("Lesson 4 - Saved counter",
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
            if (!event->key.repeat && event->key.key == SDLK_SPACE && app->count < MAX_COUNT) {
                ++app->count;
                save_count(app);
            }
            if (!event->key.repeat && event->key.key == SDLK_R) {
                app->count = 0;
                save_count(app);
            }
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
    SDL_free(app->save_path);
    free(app);
}
