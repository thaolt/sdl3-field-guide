#ifndef WORKSHOP_STORAGE_H
#define WORKSHOP_STORAGE_H
#include <stdbool.h>
#include "model.h"

void settings_load(Counter *counter);
bool settings_save(const Counter *counter);
#endif
