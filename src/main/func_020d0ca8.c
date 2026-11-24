#include "types.h"
extern u32 func_02049dac(u32, u32);
extern u32 Mem_AllocTailByCategory(u32, u32);
extern void func_0204a2bc(u32, u32, u32, u32);
extern void MI_CpuFill8(void *, u32, u32);
extern void func_020278d8(void *);
extern void func_020304dc(u32, u32);
extern void Mem_FreeAny(u32);
void func_020d0ca8(u32 a)
{
    struct { u8 b0; u8 p1[3]; u16 h4; u8 rest[0x246]; } s;
    u32 r5 = func_02049dac(a, 1);
    u32 r4 = Mem_AllocTailByCategory(r5, 1);
    func_0204a2bc(a, 0, r5, r4);
    MI_CpuFill8(&s, 0, 0x24c);
    s.b0 = 2;
    s.h4 = 0;
    func_020278d8(&s);
    func_020304dc(r4, r5);
    Mem_FreeAny(r4);
}
