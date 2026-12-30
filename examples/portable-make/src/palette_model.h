#ifndef PALETTE_MODEL_H
#define PALETTE_MODEL_H

enum { PALETTE_MODEL_COLOR_COUNT = 3 };

typedef struct {
    unsigned int color_index;
} PaletteModel;

void palette_model_init(PaletteModel *model);
void palette_model_advance(PaletteModel *model);
unsigned int palette_model_get_color_index(const PaletteModel *model);

#endif
