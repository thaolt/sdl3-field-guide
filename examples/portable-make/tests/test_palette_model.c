#include "palette_model.h"

#include <stdio.h>

static int expect_index(const PaletteModel *model, unsigned int expected)
{
    const unsigned int actual = palette_model_get_color_index(model);
    if (actual != expected) {
        fprintf(stderr, "expected palette index %u, got %u\n", expected, actual);
        return 0;
    }
    return 1;
}

int main(void)
{
    PaletteModel model;
    palette_model_init(&model);
    if (!expect_index(&model, 0u)) return 1;

    palette_model_advance(&model);
    if (!expect_index(&model, 1u)) return 1;
    palette_model_advance(&model);
    if (!expect_index(&model, 2u)) return 1;
    palette_model_advance(&model);
    if (!expect_index(&model, 0u)) return 1;

    puts("palette model test passed");
    return 0;
}
