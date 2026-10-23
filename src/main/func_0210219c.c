#include "types.h"
typedef struct { u32 pad[5]; u32 f14; u8 *f18; s32 f1c; u32 a:1; u32 b:1; } O;
extern void func_02030454(u8 *p);
extern void func_02086118(u8 *p);
extern void func_0208610c(u8 *p);
extern s32 func_020836e8(u8 *a, s32 b);
s32 func_0210219c(O *o)
{
    if (o->f18 == 0) {
        return 1;
    }
    if (func_020836e8(o->f18, o->f1c) == 0) {
    if (o->a == 1) {
        func_02030454(o->f18);
    } else if (o->b == 1) {
        func_02086118(o->f18);
    } else {
        func_0208610c(o->f18);
    }
    o->f18 = 0;
        return 1;
    }
    return 0;
}
