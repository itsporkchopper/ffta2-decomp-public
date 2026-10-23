#include "types.h"
typedef struct { u32 f0; u8 *f4; u32 f8, fc, f10; u8 *f14; s32 f18; u32 f1c, f20; } O;
extern void func_02009594(u32 a, u32 b, u32 c);
extern void func_0208610c(u8 *a);
void func_02101ea8(O *o, s32 a)
{
    if (o->f18 != -1) {
        if (a != 0) {
            func_02009594(0x5000600, 0, 0x200);
        }
        o->f18 = -1;
    }
    if (o->f14 != 0) {
        func_0208610c(o->f14);
        o->f14 = 0;
    }
}
