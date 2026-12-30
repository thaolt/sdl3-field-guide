/* Exercise the real callbacks with SDL's dummy video driver. */
#define SDL_MAIN_HANDLED
#include "../05-layout/main.c"
#undef main
#include <assert.h>

int main(void)
{
    SDL_SetMainReady();
    void *state = NULL;
    assert(SDL_AppInit(&state, 0, NULL) == SDL_APP_CONTINUE);
    App *app = state;
    assert(app->counter.color_index == 0);
    SDL_Event event = {0};
    event.type = SDL_EVENT_KEY_DOWN;
    event.key.key = SDLK_SPACE;
    assert(SDL_AppEvent(state, &event) == SDL_APP_CONTINUE);
    assert(app->counter.color_index == 1);
    assert(SDL_AppIterate(state) == SDL_APP_CONTINUE);
    SDL_AppQuit(state, SDL_APP_SUCCESS);
    SDL_Quit();

    state = NULL;
    assert(SDL_AppInit(&state, 0, NULL) == SDL_APP_CONTINUE);
    app = state;
    assert(app->counter.color_index == 1);
    event = (SDL_Event){0};
    event.type = SDL_EVENT_MOUSE_BUTTON_DOWN;
    event.button.windowID = SDL_GetWindowID(app->window);
    event.button.button = SDL_BUTTON_LEFT;
    event.button.x = 400;
    event.button.y = 225;
    assert(SDL_AppEvent(state, &event) == SDL_APP_CONTINUE);
    assert(app->counter.color_index == 2);
    event = (SDL_Event){0};
    event.type = SDL_EVENT_FINGER_DOWN;
    event.tfinger.windowID = SDL_GetWindowID(app->window);
    event.tfinger.x = 0.5f;
    event.tfinger.y = 0.5f;
    assert(SDL_AppEvent(state, &event) == SDL_APP_CONTINUE);
    assert(app->counter.color_index == 0);
    SDL_AppQuit(state, SDL_APP_SUCCESS);
    SDL_Quit();
    return 0;
}
