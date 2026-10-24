#include "types.h"

typedef struct { u8 pad[0x10]; u8 *f10; u8 pad2[0x0c]; } E;
extern E data_0212e4e8[];

extern s32 func_020fa2ac(s32, s32);
extern void func_02084888(s32);
extern s32 func_02084a98(void);
extern s32 func_02084844(s32);
extern u32 func_02002cc0(s32, s32);
extern void func_02009650(u8 *, void *, u32);

s32 func_020850f8(s32 id, s32 *out1, s32 *out2)
{
    E *e;
    u16 idx;
    u8 *t;
    u32 v;
    s32 r;
    if (id == 1) {
        if (out1 != 0) {
            *out1 = func_020fa2ac(0, 0);
        }
        if (out2 != 0) {
            *out2 = 0;
        }
        return func_020fa2ac(0, 0);
    }
    if (id == 0x32e8) {
        if (out1 != 0) {
            *out1 = func_020fa2ac(1, 0);
        }
        if (out2 != 0) {
            *out2 = 0;
        }
        return func_020fa2ac(1, 0);
    }
    func_02084888(id);
    if (func_02084a98() != 2) {
        return 0;
    }
    e = &data_0212e4e8[func_02084844(id)];
    idx = func_02002cc0(id, 1000);
    t = e->f10;
    if (*(u16 *)t <= idx) {
        return 0;
    }
    func_02009650(t + (idx * 10 + 6), &v, 4);
    r = (s32)(e->f10 + v);
    if (out1 != 0) {
        *out1 = r;
    }
    return r;
}
