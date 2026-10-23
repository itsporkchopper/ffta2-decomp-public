#include "types.h"

typedef struct Obj {
    u8 pad0[0x88];
    s32 f88_0 : 16;
    s32 f88_16 : 1;
    s32 f88_17 : 1;
    s32 f88_18 : 1;
} Obj;

extern void func_020b274c(Obj *o, s32 a);
extern void func_020b2658(Obj *o);
extern void func_020de61c(Obj *o);

void func_020dea48(Obj *o, s32 flag)
{
    if (o == 0) return;
    if (o->f88_17 != 0) return;
    if (flag != 0) {
        func_020b274c(o, 0);
        func_020b2658(o);
        func_020de61c(o);
        o->f88_17 = 1;
        o->f88_18 = 0;
    } else {
        func_020b2658(o);
    }
    o->f88_16 = 0;
}
