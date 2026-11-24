#include "types.h"

typedef struct { u32 a, b; } S;

typedef struct O {
    u8 pad0[8];
    u32 f8;
    u32 fc;
    u8 pad10[0x20];
    S s30;
} O;

extern u32 FSi_SendCommand(O *, u32);

BOOL FS_OpenFileFast(O *o, S s)
{
    if (s.a == 0) {
        return 0;
    }
    o->f8 = s.a;
    o->s30 = s;
    if (FSi_SendCommand(o, 6) == 0) {
        return 0;
    }
    o->fc |= 0x10;
    o->fc &= ~0x20;
    return 1;
}
