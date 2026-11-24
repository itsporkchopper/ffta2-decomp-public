#include "types.h"

typedef struct O {
    u8 pad0[0x1c];
    u32 flags;
    u8 pad20[8];
    u32 f28, f2c, f30, f34, f38, f3c, f40, f44, f48, f4c, f50;
} O;

extern void FSi_ReadMemCallback(void);
extern void FSi_WriteMemCallback(void);

BOOL FS_LoadArchive(O *o, u32 a, u32 b, u32 c, u32 d, u32 e, void *f, void *g)
{
    o->f28 = a;
    o->f30 = c;
    o->f2c = o->f3c = b;
    o->f38 = e;
    o->f34 = o->f40 = d;
    o->f48 = f ? (u32)f : (u32)FSi_ReadMemCallback;
    o->f4c = g ? (u32)g : (u32)FSi_WriteMemCallback;
    o->f50 = o->f48;
    o->f44 = 0;
    o->flags |= 2;
    return 1;
}
