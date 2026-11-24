#include "types.h"
typedef struct { u32 pad[5]; u32 f14; u8 *f18; s32 f1c; u32 a:1; u32 b:1; } O;
extern void Mem_FreeAny(u8 *p);
extern void func_02086118(u8 *p);
extern void Mem_FreeThunk(u8 *p);
extern s32 SubBgChar_AllocBytes(u32 a, u32 b);
extern void DC_FlushRange(u8 *a, u32 b);
extern void GXS_LoadBG0Char(u8 *a, s32 b, u32 c);
extern void GXS_LoadBG1Char(u8 *a, s32 b, u32 c);
extern void GXS_LoadBG2Char(u8 *a, s32 b, u32 c);
extern void GXS_LoadBG3Char(u8 *a, s32 b, u32 c);
void func_021020b0(O *o, u32 a)
{
    if (o->f1c != -1) {
        return;
    }
    o->f1c = SubBgChar_AllocBytes(a, o->f14);
    DC_FlushRange(o->f18, o->f14);
    switch (a) {
    case 0:
        GXS_LoadBG0Char(o->f18, o->f1c, o->f14);
        break;
    case 1:
        GXS_LoadBG1Char(o->f18, o->f1c, o->f14);
        break;
    case 2:
        GXS_LoadBG2Char(o->f18, o->f1c, o->f14);
        break;
    case 3:
        GXS_LoadBG3Char(o->f18, o->f1c, o->f14);
        break;
    }
    if (o->a == 1) {
        Mem_FreeAny(o->f18);
    } else if (o->b == 1) {
        func_02086118(o->f18);
    } else {
        Mem_FreeThunk(o->f18);
    }
    o->f18 = 0;
}
