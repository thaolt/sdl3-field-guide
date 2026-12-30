#include <assert.h>
#include "model.h"

int main(void)
{
    Counter counter = {0};
    for (unsigned int i = 1; i <= COLOR_COUNT * 2; ++i) {
        counter_next(&counter);
        assert(counter.color_index == i % COLOR_COUNT);
    }
    return 0;
}
