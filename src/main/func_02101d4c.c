#include "types.h"
typedef struct { u32 f0; u8 *f4; u32 f8, fc, f10; u8 *f14; s32 f18; u32 f1c, f20; } O;
extern void DC_FlushRange(u8 *a, u32 b);
extern void GXS_LoadOBJPltt(u8 *a, s32 b, u32 c);
extern void Mem_FreeThunk(u8 *a);
void func_02101d4c(O *o)
{
    if (o->f18 != -1) {
        return;
    }
    o->f18 = 0;
    DC_FlushRange(o->f14, o->f10);
    GXS_LoadOBJPltt(o->f14, o->f18, o->f10);
    if (o->f20 & 1) {
        return;
    }
    Mem_FreeThunk(o->f14);
    o->f14 = 0;
}
