#include "types.h"
#pragma opt_propagation off

typedef struct { u8 pad[0x10]; u8 *f10; u8 pad2[0x0c]; } E;
extern E data_0212e4e8[];

extern s32 func_020fa2ac(s32, s32);
extern s32 func_0204ab30(void);
extern s32 func_0208481c(void);
extern s32 func_02084a98(void);
extern s32 func_02084844(s32);
extern u32 func_02002cc0(s32, s32);
extern void func_02009650(u8 *, void *, u32);

s32 func_02085258(s32 id)
{
    E *e;
    u16 idx;
    u8 *t;
    u32 v;
    s32 n;
    if (id == 1) {
        func_020fa2ac(0, 0);
        return func_0204ab30();
    }
    if (id == 0x32e8) {
        func_020fa2ac(1, 0);
        return func_0204ab30();
    }
    n = func_02084844(id);
    func_0208481c();
    if (func_02084a98() != 2) {
        return 0;
    }
    e = &data_0212e4e8[n];
    idx = func_02002cc0(id, 1000);
    t = e->f10;
    if (*(u16 *)t <= idx) {
        return 0;
    }
    func_02009650(t + (idx * 10 + 2), &v, 4);
    return v - 1;
}
