#include "types.h"

typedef struct { u32 w0; u16 h4; u16 h6; } P;
extern u32 data_0211e9a0;
extern void func_0200694c(u32, P *, u32);
extern void func_020069d0(u32, P *, u32);
extern void func_02009414(u32, u32, u32);
extern void WaitByLoop(u32);
void func_02006834(void)
{
    P *p;
    if (data_0211e9a0 != 0) {
        return;
    }
    ((P *)0x27ffff0)->w0 = 0;
    data_0211e9a0 = 1;
    func_0200694c(0x7e, (P *)0x27ffff0, 0);
    p = (P *)0x27ffff0;
    while (p->h6 != 0) {
        WaitByLoop(0x400);
    }
    ((s32 *)0x27fffb0)[0] = -1;
    ((s32 *)0x27fffb0)[1] = -1 << 16;
    func_02009414(0, 0x27fffc0, 0x28);
    *(vu16 *)0x4000204 |= 0x800;
    *(vu16 *)0x4000204 |= 0x80;
    func_020069d0(0x7e, (P *)0x27ffff0, 0);
    func_0200694c(0x7f, (P *)0x27ffff0, 0);
}
