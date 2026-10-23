#include "types.h"

typedef struct Obj {
    u8 pad0[0x98];
    s32 f98_0 : 1;
    s32 f98_1 : 1;
    s32 f98_2 : 1;
    s32 f98_3 : 1;
    s32 f98_4 : 1;
    s32 f98_5 : 1;
    s32 f98_6 : 1;
    s32 f98_7 : 1;
    s32 f9c;
} Obj;

extern void func_020b274c(Obj *o, s32 a);
extern void func_020b2658(Obj *o);
extern void func_020dd6b4(Obj *o);

void func_020de188(Obj *o, s32 flag)
{
    if (o == 0) return;
    if (o->f98_7 != 0) return;
    o->f9c = 0;
    if (flag != 0) {
        func_020b274c(o, 0);
        func_020b2658(o);
        func_020dd6b4(o);
        o->f98_7 = 1;
        return;
    }
    func_020b2658(o);
}
