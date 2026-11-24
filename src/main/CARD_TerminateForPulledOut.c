#include "types.h"
extern void MI_StopDma(u32);
extern s32 PM_ForceToPowerOff(void);
extern void OS_SpinWait(u32);
extern void CARDi_SendtoPxi(u32, u32);
extern void OS_Terminate(void);
void CARD_TerminateForPulledOut(void) {
    u32 f = 1;
    s32 r;
    MI_StopDma(0);
    MI_StopDma(f);
    MI_StopDma(2);
    MI_StopDma(3);
    if (((*(u16 *)0x27fffa8 & 0x8000) >> 15) != 0) {
        r = PM_ForceToPowerOff();
        if (r == 4) {
            do {
                OS_SpinWait(0xa3a47);
                r = PM_ForceToPowerOff();
            } while (r == 4);
        }
        if (r == 0) f = 0;
    }
    if (f != 0) {
        CARDi_SendtoPxi(1, 1);
    }
    OS_Terminate();
}
