#include "types.h"

typedef struct O {
    u8 pad0[8];
    u32 f8;
    u32 fc;
    u8 pad10[0x20];
    u32 f30, f34, f38;
} O;

extern u32 FSi_SendCommand(O *, u32);

BOOL FS_OpenFileDirect(O *o, u32 a, u32 b, u32 c, u32 d)
{
    o->f8 = a;
    o->f38 = d;
    o->f30 = b;
    o->f34 = c;
    if (FSi_SendCommand(o, 7) == 0) {
        return 0;
    }
    o->fc |= 0x10;
    o->fc &= ~0x20;
    return 1;
}
