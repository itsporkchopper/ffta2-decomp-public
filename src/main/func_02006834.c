#include "types.h"

typedef struct { u32 w0; u16 h4; u16 h6; } P;
extern u32 data_0211e9a0;
extern P abs_027ffff0;
extern void func_0200694c(u32, P *, u32);
extern void func_020069d0(u32, P *, u32);
extern void MIi_CpuClear32(u32, u32, u32);
extern void WaitByLoop(u32);
void func_02006834(void)
{
    P *p;
    if (data_0211e9a0 != 0) {
        return;
    }
    data_0211e9a0 = 1;
    (&abs_027ffff0)->w0 = 0;
    func_0200694c(0x7e, &abs_027ffff0, 0);
    p = &abs_027ffff0;
    while (p->h6 != 0) {
        WaitByLoop(0x400);
    }
    ((s32 *)0x27fffb0)[0] = -1;
    ((s32 *)0x27fffb0)[1] = -0x10000;
    MIi_CpuClear32(0, 0x27fffc0, 0x28);
    *(vu16 *)0x4000204 |= 0x800;
    *(vu16 *)0x4000204 |= 0x80;
    func_020069d0(0x7e, &abs_027ffff0, 0);
    func_0200694c(0x7f, &abs_027ffff0, 0);
}
