#include "types.h"
extern void OS_Terminate(void);
extern u32 OS_GetLockID(void);
extern void CARD_LockRom(u32);
extern void MI_StopDma(u32);
extern void OS_SetIrqMask(u32);
extern void OS_ResetRequestIrqMask(u32);
extern void OSi_SendToPxi(u32);
extern void OSi_DoResetSystem(void);
void OS_ResetSystem(u32 arg) {
    s32 cond = (*(vu16 *)0x027ffc40 == 2) ? 1 : 0;
    if (cond != 0) {
        OS_Terminate();
    }
    CARD_LockRom((u16)OS_GetLockID());
    MI_StopDma(0);
    MI_StopDma(1);
    MI_StopDma(2);
    MI_StopDma(3);
    OS_SetIrqMask(0x40000);
    OS_ResetRequestIrqMask(-1);
    *(vu32 *)0x027ffc20 = arg;
    OSi_SendToPxi(0x10);
    OSi_DoResetSystem();
}
