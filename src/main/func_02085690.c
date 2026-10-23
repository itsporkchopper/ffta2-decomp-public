#include "types.h"
#pragma opt_propagation off

typedef struct { u8 pad[0x10]; u8 *f10; u8 pad2[0x0c]; } E;
extern E data_0212e4e8[];

extern u8 *func_02083348(void);
extern s32 func_02084844(s32);
extern s32 func_0208481c(void);
extern s32 func_02084a98(s32);
extern void func_02084bc0(s32, s32);
extern void func_02084d38(s32);
extern u32 func_02002cc0(s32, s32);
extern void func_02009650(u8 *, void *, u32);
extern void func_0204abc8(u8 *, u8 *);

void func_02085690(void)
{
    u8 *a;
    E *e;
    s32 m;
    u16 idx;
    u32 w;
    u32 v;
    a = func_02083348();
    e = (E *)func_02084844(0x32e8);
    m = func_0208481c();
    idx = func_02002cc0(0x32e8, 1000);
    e = &data_0212e4e8[(s32)e];
    if (func_02084a98(m) != 2) {
        func_02084bc0(8, 13);
        func_02009650(e->f10 + (idx * 10 + 6), &w, 4);
        func_0204abc8(a + 0x18, e->f10 + w);
        func_02084d38(13);
        return;
    }
    func_02009650(e->f10 + (idx * 10 + 6), &v, 4);
    func_0204abc8(a + 0x18, e->f10 + v);
}
