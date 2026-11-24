#include "types.h"
typedef struct { u8 n; u8 pad[3]; u8 *p; } E;
typedef struct { u32 f0; u8 *f4; u32 f8; E *fc; u32 f10, f14; u8 *f18; s32 f1c; u32 f20; u32 f24; } O;
extern s32 Heap_AllocById(u32 a, u32 b);
extern void DC_FlushRange(u8 *a, u32 b);
extern void GXS_LoadOBJ(u8 *a, s32 b, u32 c);
extern void Mem_FreeThunk(u8 *p);
void func_0210289c(O *o)
{
    if (o->f1c != -1) {
        return;
    }
    o->f1c = Heap_AllocById(10, o->f14);
    DC_FlushRange(o->f18, o->f14);
    GXS_LoadOBJ(o->f18, o->f1c, o->f14);
    if (o->f24 & 1) {
        return;
    }
    Mem_FreeThunk(o->f18);
    o->f18 = 0;
}
