#include <SDL3/SDL.h>
#include "storage.h"

static char *settings_path(void)
{
    char *directory = SDL_GetPrefPath("FieldGuide", "ColorCounter");
    char *path = NULL;
    if (!directory) return NULL;
    SDL_asprintf(&path, "%scolor.txt", directory);
    SDL_free(directory);
    return path;
}

void settings_load(Counter *counter)
{
    char *path = settings_path();
    if (!path) return;
    size_t size = 0;
    char *data = SDL_LoadFile(path, &size);
    if (data && size == 1 && data[0] >= '0' &&
        data[0] < '0' + COLOR_COUNT)
        counter->color_index = (unsigned int)(data[0] - '0');
    SDL_free(data);
    SDL_free(path);
}

bool settings_save(const Counter *counter)
{
    char *path = settings_path();
    if (!path) return false;
    char value = (char)('0' + counter->color_index);
    bool ok = SDL_SaveFile(path, &value, 1);
    SDL_free(path);
    return ok;
}
