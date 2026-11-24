#include "types.h"

typedef struct { u32 w0; u16 h4; u16 h6; } P;
extern u32 gOsLockInitialized;
extern P abs_027ffff0;
extern void OS_LockByWord(u32, P *, u32);
extern void OS_UnlockByWord(u32, P *, u32);
extern void MIi_CpuClear32(u32, u32, u32);
extern void WaitByLoop(u32);
void OS_InitLock(void)
{
    P *p;
    if (gOsLockInitialized != 0) {
        return;
    }
    gOsLockInitialized = 1;
    (&abs_027ffff0)->w0 = 0;
    OS_LockByWord(0x7e, &abs_027ffff0, 0);
    p = &abs_027ffff0;
    while (p->h6 != 0) {
        WaitByLoop(0x400);
    }
    ((s32 *)0x27fffb0)[0] = -1;
    ((s32 *)0x27fffb0)[1] = -0x10000;
    MIi_CpuClear32(0, 0x27fffc0, 0x28);
    *(vu16 *)0x4000204 |= 0x800;
    *(vu16 *)0x4000204 |= 0x80;
    OS_UnlockByWord(0x7e, &abs_027ffff0, 0);
    OS_LockByWord(0x7f, &abs_027ffff0, 0);
}
