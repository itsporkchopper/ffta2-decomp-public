#include "types.h"

typedef struct {
    u8 p0[0x78];
    u32 f78_0 : 7;
    u32 f78_7 : 1;
    u32 f78_r : 24;
    u8 p1[0x2c];
    u32 fa8;
    void *fac;
    u32 fb0;
    u16 fb4;
} O;

extern void func_020e2948(O *o);
extern void func_020b25c8(void *o);

void func_020e29b4(O *o)
{
    u32 w;
    if (o->fac == 0 && o->fb4 == 0xffff) {
        return;
    }
    w = o->fa8;
    if (((s32)(w << 23) >> 31) == 0) {
        o->fa8 = w | 0x80;
    } else {
        func_020e2948(o);
    }
    if (o != 0) {
        o->f78_7 = 0;
    }
    func_020b25c8(o);
}
