#include "types.h"
typedef struct { u32 f0; u8 *f4; u32 f8, fc, f10; u8 *f14; s32 f18; u32 f1c, f20; } O;
extern void MI_CpuFill8(u32 a, u32 b, u32 c);
extern void Mem_FreeThunk(u8 *a);
void func_02101ea8(O *o, s32 a)
{
    if (o->f18 != -1) {
        if (a != 0) {
            MI_CpuFill8(0x5000600, 0, 0x200);
        }
        o->f18 = -1;
    }
    if (o->f14 != 0) {
        Mem_FreeThunk(o->f14);
        o->f14 = 0;
    }
}
