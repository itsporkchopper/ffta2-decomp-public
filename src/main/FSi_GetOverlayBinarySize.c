#include "types.h"

typedef struct O {
    u8 pad0[8];
    u32 f8;
    u8 padc[0x10];
    u32 low : 24;
    u32 hi : 8;
} O;

u32 FSi_GetOverlayBinarySize(O *o)
{
    if (o->hi & 1) {
        return o->low;
    }
    return o->f8;
}
