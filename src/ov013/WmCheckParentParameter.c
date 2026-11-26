#include "types.h"

typedef struct { u8 p0[4]; u16 f4; u8 p6[0x12]; u16 f18; u8 p1a[0x18]; u16 f32; } S;

s32 WmCheckParentParameter(S *s)
{
    if (s->f4 > 0x70) {
        return 0;
    }
    if (s->f18 < 10 || s->f18 > 0x3e8) {
        return 0;
    }
    if (s->f32 < 1 || s->f32 > 14) {
        return 0;
    }
    return 1;
}
