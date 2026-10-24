#include "types.h"
#pragma opt_propagation off

typedef struct { u8 pad[0x10]; u8 *f10; u8 pad2[0x0c]; } E;
extern E data_0212e4e8[];

extern s32 func_020fa2ac(s32, s32);
extern s32 func_02085258(s32);
extern s32 func_02084d58(u32, u8 *, s32);
extern s32 func_02084844(s32);
extern s32 func_0208481c(void);
extern s32 func_02084a98(void);
extern u32 func_02002cc0(s32, s32);
extern void func_02009650(u8 *, void *, u32);

s32 func_02085498(s32 id, s32 arg)
{
    s32 h;
    E *e;
    u16 idx;
    u8 *t;
    u32 a;
    u32 off;
    u32 v;
    if (id == 1) {
        h = func_020fa2ac(0, 0);
        a = func_02085258(id) + 1;
        return func_02084d58(a, (u8 *)h, 0);
    }
    if (id == 0x32e8) {
        h = func_020fa2ac(1, 0);
        a = func_02085258(id) + 1;
        return func_02084d58(a, (u8 *)h, 0);
    }
    e = (E *)func_02084844(id);
    func_0208481c();
    if (func_02084a98() != 2) {
        return 0;
    }
    e = &data_0212e4e8[(s32)e];
    idx = func_02002cc0(id, 1000);
    t = e->f10;
    if (*(u16 *)t <= idx) {
        return 0;
    }
    off = idx * 10;
    func_02009650(t + (off + 2), &a, 4);
    func_02009650(t + (off + 6), &v, 4);
    return func_02084d58(a, t + v, arg);
}
