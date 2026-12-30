#include "model.h"

void counter_next(Counter *counter)
{
    counter->color_index = (counter->color_index + 1u) % COLOR_COUNT;
}
