#ifndef WORKSHOP_MODEL_H
#define WORKSHOP_MODEL_H

enum { COLOR_COUNT = 3 };
typedef struct {
    unsigned int color_index;
} Counter;

void counter_next(Counter *counter);

#endif
