#include "types.h"
extern u8 data_0211c078[];
extern u8 data_0211c098[];
extern struct { u32 a, b, c; } data_02128f94;
extern u32 func_0201fe38(void *p);
extern s32 func_0201fea0(u32 h);
extern u32 Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
extern void func_0201ffa4(u32 h, u32 p, s32 n);
extern void func_0201ffe8(u32 h);
void func_0203c8b0(void)
{
    u32 h;
    s32 n;
    u32 p;
    h = func_0201fe38(data_0211c078);
    n = func_0201fea0(h);
    p = Mem_AllocFromHeap(0, n >= 0 ? n : -n, 4, 0);
    data_02128f94.b = p;
    func_0201ffa4(h, p, n);
    func_0201ffe8(h);
    h = func_0201fe38(data_0211c098);
    n = func_0201fea0(h);
    p = Mem_AllocFromHeap(0, n >= 0 ? n : -n, 4, 0);
    data_02128f94.c = p;
    func_0201ffa4(h, p, n);
    func_0201ffe8(h);
}
