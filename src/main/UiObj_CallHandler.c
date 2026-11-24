#include "types.h"

typedef struct O {
    s32 (*fn)(struct O *o, void *v);
} O;

s32 UiObj_CallHandler(O *o, void *v)
{
    if (o->fn == 0) {
        return 0;
    }
    return o->fn(o, v);
}
