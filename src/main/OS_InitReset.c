#include "types.h"
extern u16 OSi_IsResetOccurred[];
extern void PXI_Init(void);
extern s32 PXI_IsCallbackReady(u32, u32);
extern void PXI_SetFifoRecvCallback(u32, void *);
extern void OSi_CommonCallback(void);
void OS_InitReset(void) {
    if (OSi_IsResetOccurred[1] != 0) return;
    OSi_IsResetOccurred[1] = 1;
    PXI_Init();
    while (PXI_IsCallbackReady(0xc, 1) == 0) {}
    PXI_SetFifoRecvCallback(0xc, OSi_CommonCallback);
}
