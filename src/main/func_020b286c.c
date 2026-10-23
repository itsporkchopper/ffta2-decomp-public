#include "types.h"

typedef struct {
    u8 pad[0x64];
    s32 f64;
} O;

void func_020b286c(O *o, float f)
{
    float v;

    if (o == 0) {
        return;
    }
    if (f > 0.0f) {
        v = 0.5f + 4096.0f * f;
    } else {
        v = 4096.0f * f - 0.5f;
    }
    o->f64 = (s32)v;
}
