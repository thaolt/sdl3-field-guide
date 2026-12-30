#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

enum { CANVAS_WIDTH = 800, CANVAS_HEIGHT = 450, TEXT_CAPACITY = 160 };

typedef struct {
    SDL_Window *window;
    SDL_Renderer *renderer;
    char committed[TEXT_CAPACITY];
    char composition[TEXT_CAPACITY];
} App;

static void update_title(App *app)
{
    char title[TEXT_CAPACITY * 2 + 64];
    SDL_snprintf(title, sizeof(title), "Committed: %s | composing: %s",
                 app->committed, app->composition);
    SDL_SetWindowTitle(app->window, title);
}

static void append_committed_text(App *app, const char *text)
{
    const size_t used = strlen(app->committed);
    const size_t added = strlen(text);
    if (used + added >= sizeof(app->committed)) {
        SDL_Log("Text buffer is full; ignored this text event");
        return;
    }
    memcpy(app->committed + used, text, added + 1);
}

static void delete_last_codepoint(App *app)
{
    const size_t length = strlen(app->committed);
    if (length == 0) return;

    const char *cursor = app->committed + length;
    SDL_StepBackUTF8(app->committed, &cursor);
    app->committed[cursor - app->committed] = '\0';
}

static bool draw(App *app)
{
    return SDL_SetRenderDrawColor(app->renderer, 22, 34, 48, 255) &&
           SDL_RenderClear(app->renderer) &&
           SDL_SetRenderDrawColor(app->renderer, 240, 244, 245, 255) &&
           SDL_RenderDebugText(app->renderer, 24.0f, 24.0f, "Type in the window. Read the title for committed/composing text.") &&
           SDL_RenderDebugText(app->renderer, 24.0f, 56.0f, "Backspace deletes one UTF-8 code point; Escape quits.") &&
           SDL_RenderPresent(app->renderer);
}

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    App *app = calloc(1, sizeof(*app));
    if (!app) return SDL_APP_FAILURE;
    *appstate = app;

    if (!SDL_Init(SDL_INIT_VIDEO) ||
        !SDL_CreateWindowAndRenderer("Lesson 5 - Text input",
                                     CANVAS_WIDTH, CANVAS_HEIGHT,
                                     SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY,
                                     &app->window, &app->renderer) ||
        !SDL_SetRenderLogicalPresentation(app->renderer, CANVAS_WIDTH, CANVAS_HEIGHT,
                                          SDL_LOGICAL_PRESENTATION_LETTERBOX)) {
        SDL_Log("Startup: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }
    if (!SDL_StartTextInput(app->window)) {
        SDL_Log("SDL_StartTextInput: %s", SDL_GetError());
    }
    update_title(app);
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
            if (event->key.key == SDLK_BACKSPACE) {
                delete_last_codepoint(app);
                update_title(app);
            }
            break;
        case SDL_EVENT_TEXT_INPUT:
            append_committed_text(app, event->text.text);
            app->composition[0] = '\0';
            update_title(app);
            break;
        case SDL_EVENT_TEXT_EDITING:
            SDL_snprintf(app->composition, sizeof(app->composition), "%s", event->edit.text);
            update_title(app);
            break;
        case SDL_EVENT_WINDOW_FOCUS_LOST:
            SDL_StopTextInput(app->window);
            break;
        case SDL_EVENT_WINDOW_FOCUS_GAINED:
            SDL_StartTextInput(app->window);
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

    if (app->window) SDL_StopTextInput(app->window);
    if (app->renderer) SDL_DestroyRenderer(app->renderer);
    if (app->window) SDL_DestroyWindow(app->window);
    free(app);
}
