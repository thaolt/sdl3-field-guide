#ifndef PORTABLE_MAKE_APP_H
#define PORTABLE_MAKE_APP_H

#include <SDL3/SDL.h>

typedef struct App App;

App *app_create(void);
void app_destroy(App *app);
SDL_AppResult app_handle_event(App *app, const SDL_Event *event);
SDL_AppResult app_iterate(App *app);

#endif
