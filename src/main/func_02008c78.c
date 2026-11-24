#include "types.h"
extern void OS_Terminate(void);
extern u32 OS_GetLockID(void);
extern void func_0200f5d8(u32);
extern void MI_StopDma(u32);
extern void OS_SetIrqMask(u32);
extern void OS_ResetRequestIrqMask(u32);
extern void func_02008c4c(u32);
extern void OSi_DoResetSystem(void);
void func_02008c78(u32 arg) {
    s32 cond = (*(vu16 *)0x027ffc40 == 2) ? 1 : 0;
    if (cond != 0) {
        OS_Terminate();
    }
    func_0200f5d8((u16)OS_GetLockID());
    MI_StopDma(0);
    MI_StopDma(1);
    MI_StopDma(2);
    MI_StopDma(3);
    OS_SetIrqMask(0x40000);
    OS_ResetRequestIrqMask(-1);
    *(vu32 *)0x027ffc20 = arg;
    func_02008c4c(0x10);
    OSi_DoResetSystem();
}
