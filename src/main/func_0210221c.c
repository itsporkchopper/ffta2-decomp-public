#include "types.h"
typedef struct { u32 pad[5]; u32 f14; u8 *f18; s32 f1c; u32 a:1; u32 b:1; } O;
extern void Mem_FreeAny(u8 *p);
extern void func_02086118(u8 *p);
extern void Mem_FreeThunk(u8 *p);
extern u32 SubBgChar_GetAddress(u32 a, u32 off);
extern void MI_CpuFill8(u32 a, u32 b, u32 c);
extern void func_020a2190(u32 a, s32 b);
void func_0210221c(O *o, u32 a, s32 c)
{
    u32 n;
    u32 r;
    if (o->f1c != -1) {
        if (c != 0) {
            n = o->f14;
            r = SubBgChar_GetAddress(a, o->f1c);
            MI_CpuFill8(r, 0, n);
        }
        func_020a2190(a, o->f1c);
        o->f1c = -1;
    }
    if (o->f18 != 0) {
    if (o->a == 1) {
        Mem_FreeAny(o->f18);
    } else if (o->b == 1) {
        func_02086118(o->f18);
    } else {
        Mem_FreeThunk(o->f18);
    }
    o->f18 = 0;
    }
}
