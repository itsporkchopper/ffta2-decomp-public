#include "types.h"
extern struct { u32 pad[2]; u32 f8; } data_02130174;
extern u8 data_0211d344[];
extern u32 func_0201fe38(void *);
extern u32 func_0201fea0(u32);
extern u32 Mem_AllocFromHeap(s32, u32, s32, s32);
extern void func_0201ffa4(u32, u32, u32);
extern void func_0201ffe8(u32);
void func_020a97ac(void)
{
    u32 h, n;
    h = func_0201fe38(data_0211d344);
    n = func_0201fea0(h);
    data_02130174.f8 = Mem_AllocFromHeap(0, n, 6, 0);
    func_0201ffa4(h, data_02130174.f8, n);
    func_0201ffe8(h);
}
