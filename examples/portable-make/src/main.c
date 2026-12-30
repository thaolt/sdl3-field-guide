#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "app.h"

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[])
{
    (void)argc;
    (void)argv;

    App *app = app_create();
    if (!app) return SDL_APP_FAILURE;
    *appstate = app;
    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event)
{
    return app_handle_event(appstate, event);
}

SDL_AppResult SDL_AppIterate(void *appstate)
{
    return app_iterate(appstate);
}

void SDL_AppQuit(void *appstate, SDL_AppResult result)
{
    (void)result;
    app_destroy(appstate);
}
