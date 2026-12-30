#include "palette_model.h"

void palette_model_init(PaletteModel *model)
{
    model->color_index = 0;
}

void palette_model_advance(PaletteModel *model)
{
    model->color_index =
        (model->color_index + 1u) % PALETTE_MODEL_COLOR_COUNT;
}

unsigned int palette_model_get_color_index(const PaletteModel *model)
{
    return model->color_index;
}
