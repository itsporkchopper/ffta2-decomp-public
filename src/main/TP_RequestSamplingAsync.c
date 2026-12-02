#include "types.h"

typedef struct {
    u8 pad0[4];
    void (*cb)(u32, u32, u32);
    u8 pad8[0x30];
    u16 requestErrorFlags;
    u16 busyRequestFlags;
} T;

extern T gTouchPanelSdkState;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);
extern s32 PXI_SendWordByFifo(u32, u32, u32);

static inline BOOL ok(void)
{
    return PXI_SendWordByFifo(6, 0x3000000, 0) >= 0;
}

void TP_RequestSamplingAsync(void)
{
    u32 savedInterruptState = OS_DisableInterrupts();
    if (!ok()) {
        OS_RestoreInterrupts(savedInterruptState);
        gTouchPanelSdkState.requestErrorFlags |= 1;
        if (gTouchPanelSdkState.cb == 0) {
            return;
        }
        gTouchPanelSdkState.cb(0, 4, 0);
        return;
    }
    gTouchPanelSdkState.busyRequestFlags |= 1;
    gTouchPanelSdkState.requestErrorFlags &= ~1;
    OS_RestoreInterrupts(savedInterruptState);
}
