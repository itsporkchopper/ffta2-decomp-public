#include "types.h"
extern u32 func_02090298(u32 x, u32 y);
typedef struct { u8 p[0x10]; u32 f10; s16 f14; s16 f16; s16 f18; } A;
s32 UnitActor_UpdateInstanceTileVertexColorMode(A *a)
{
    u32 r = func_02090298((u8)(a->f14 / 32), (u8)(a->f18 / 32));
    if (r & 0x2000) a->f10 |= 0x2000000; else a->f10 &= ~0x2000000;
    return 0;
}
