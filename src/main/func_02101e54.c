#include "types.h"
typedef struct { u32 f0; u8 *f4; u32 f8, fc, f10; u8 *f14; s32 f18; u32 f1c, f20; } O;
extern s32 func_020836e8(u8 *a, s32 b);
extern void func_0208610c(u8 *a);
s32 func_02101e54(O *o)
{
    if (o->f14 == 0) {
        return 1;
    }
    if (func_020836e8(o->f14, o->f18) == 0) {
        if (!(o->f20 & 1)) {
            func_0208610c(o->f14);
            o->f14 = 0;
        }
        return 1;
    }
    return 0;
}
