#include "types.h"
extern void PXI_SetFifoRecvCallback(u32, void *);
extern s32 SndCommand_IsAvailable(void);
extern s32 PXI_IsCallbackReady(u32, u32);
extern void OS_SpinWait(u32);
extern void SndCommand_HandleAlarmReply(void);
void SndCommand_InitPxi(void) {
    PXI_SetFifoRecvCallback(7, SndCommand_HandleAlarmReply);
    if (SndCommand_IsAvailable() == 0) return;
    if (PXI_IsCallbackReady(7, 1) != 0) return;
    do {
        OS_SpinWait(100);
    } while (PXI_IsCallbackReady(7, 1) == 0);
}
