#include "types.h"
extern struct { u8 pad[0x28]; u32 f28; } data_0212e4b0;
extern u8 data_0211ca28[];
extern void Mem_FreeThunk();
extern u32 func_0201d63c(void);
extern void OS_SPrintf();
extern u32 func_0201fe38();
extern u32 func_0201fea0(void);
extern u32 Mem_AllocFromHeap();
extern void func_0201ffa4();
extern void func_0201ffe8();
void func_02084898(void)
{
    u8 buf[0x40];
    u32 h, sz, r;
    if (data_0212e4b0.f28 != 0) {
        Mem_FreeThunk();
        data_0212e4b0.f28 = 0;
    }
    OS_SPrintf(buf, data_0211ca28, func_0201d63c());
    h = func_0201fe38(buf);
    sz = func_0201fea0();
    r = Mem_AllocFromHeap(0, sz, 6, 0);
    data_0212e4b0.f28 = r;
    func_0201ffa4(h, r, sz);
    func_0201ffe8(h);
}
