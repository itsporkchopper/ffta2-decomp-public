#include "types.h"
typedef struct { u32 f0; u8 *f4; u32 f8, fc, f10, f14; u8 *f18; s32 f1c; u32 f20; u32 a:1; u32 b:1; u32 c:1; } O;
extern void DC_FlushRange(u8 *a, u32 b);
extern void GXS_LoadBG0Scr(u8 *a, s32 b, u32 c);
extern void GXS_LoadBG1Scr(u8 *a, s32 b, u32 c);
extern void GXS_LoadBG2Scr(u8 *a, s32 b, u32 c);
extern void GXS_LoadBG3Scr(u8 *a, s32 b, u32 c);
extern void Mem_FreeAny(u8 *p);
extern void ResourceHeap_Free(u32 a, u8 *p);
extern void Mem_FreeThunk(u8 *p);
void func_0210241c(O *o, u32 a)
{
    if (o->f1c != -1) {
        return;
    }
    o->f1c = 0;
    DC_FlushRange(o->f18, o->f14);
    switch (a) {
    case 0:
        GXS_LoadBG0Scr(o->f18, o->f1c, o->f14);
        break;
    case 1:
        GXS_LoadBG1Scr(o->f18, o->f1c, o->f14);
        break;
    case 2:
        GXS_LoadBG2Scr(o->f18, o->f1c, o->f14);
        break;
    case 3:
        GXS_LoadBG3Scr(o->f18, o->f1c, o->f14);
        break;
    }
    if (o->a) {
        return;
    }
    if (o->b == 1) {
        Mem_FreeAny(o->f18);
    } else if (o->c == 1) {
        ResourceHeap_Free(4, o->f18);
    } else {
        Mem_FreeThunk(o->f18);
    }
    o->f18 = 0;
}
