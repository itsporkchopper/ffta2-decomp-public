#include "types.h"

extern u8 data_0211be84[];
extern u8 data_0211bea0[];
extern struct { u32 p0; u32 p4; u32 p8; u32 pc; } data_02127cfc;
extern void *func_0201fe38(void *);
extern u32 func_0201fea0(void *);
extern void *func_02030214(u32, u32);
extern void func_0201ffa4(void *, void *, u32);
extern void func_0201ffe8(void *);
extern u32 func_02022060(void *, u32);
extern void func_02030454(void *);

void func_02021f40(void)
{
    void *h, *b;
    u32 sz;
    h = func_0201fe38(data_0211be84);
    sz = func_0201fea0(h);
    b = func_02030214(sz, 2);
    func_0201ffa4(h, b, sz);
    func_0201ffe8(h);
    data_02127cfc.pc = func_02022060(b, 1);
    func_02030454(b);
    h = func_0201fe38(data_0211bea0);
    sz = func_0201fea0(h);
    b = func_02030214(sz, 2);
    func_0201ffa4(h, b, sz);
    func_0201ffe8(h);
    data_02127cfc.p4 = func_02022060(b, 0);
    func_02030454(b);
}
