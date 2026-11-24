#include "types.h"

typedef struct {
    u8 b0;
    u8 pad1;
    u16 pad2;
    u16 h4;
    u8 pad6[0x24c - 6];
} B;

extern u32 func_02049dac(u32, u32);
extern u32 Mem_AllocTailByCategory(u32, u32);
extern void func_0204a2bc(u32, u32, u32, u32);
extern void MI_CpuFill8(void *, u32, u32);
extern void func_020278d8(void *);
extern void func_020304dc(u32, u32);
extern void Mem_FreeAny(u32);
extern void func_02021f40(void);

void func_02021af4(void)
{
    B b;
    u32 r5;
    u32 r4;

    r5 = func_02049dac(0, 1);
    r4 = Mem_AllocTailByCategory(r5, 2);
    func_0204a2bc(0, 0, r5, r4);
    MI_CpuFill8(&b, 0, 0x24c);
    b.b0 = 2;
    b.h4 = 0;
    func_020278d8(&b);
    func_020304dc(r4, r5);
    Mem_FreeAny(r4);
    func_02021f40();
}
