#include "types.h"
extern u16 gOsTickState[];
extern void func_02008528(u32);
extern void OS_SetIrqFunction(u32, void *);
extern void OS_EnableIrqMask(u32);
extern void func_020085cc(void);
void func_02008544(void) {
    if (gOsTickState[0] != 0) return;
    gOsTickState[0] = 1;
    func_02008528(0);
    ((u32 *)gOsTickState)[2] = 0;
    ((u32 *)gOsTickState)[3] = 0;
    *(vu16 *)0x04000102 = 0;
    *(vu16 *)0x04000100 = 0;
    *(vu16 *)0x04000102 = 0xc1;
    OS_SetIrqFunction(8, func_020085cc);
    OS_EnableIrqMask(8);
    ((u32 *)gOsTickState)[1] = 0;
}
