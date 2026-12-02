#include "types.h"

typedef struct {
    u16 initialized;
    u16 pad2;
    void (*callback)(u32, u32, u32);
    u8 pad8[8];
    u16 sampleRingIndex;
    u16 pad12;
    u32 sampleRingAddress;
    u8 pad18[0x1c];
    u16 calibrationEnabled;
    u16 f36;
    u16 requestErrorFlags;
    u16 busyRequestFlags;
} TouchPanelSdkState;

extern TouchPanelSdkState gTouchPanelSdkState;
extern void PXI_Init(void);
extern s32 PXI_IsCallbackReady(u32, u32);
extern void PXI_SetFifoRecvCallback(u32, void *);
extern void TPi_TpCallback(void);

void TP_Init(void)
{
    if (gTouchPanelSdkState.initialized != 0) {
        return;
    }
    gTouchPanelSdkState.initialized = 1;
    PXI_Init();
    gTouchPanelSdkState.sampleRingIndex = 0;
    gTouchPanelSdkState.callback = 0;
    gTouchPanelSdkState.sampleRingAddress = 0;
    gTouchPanelSdkState.f36 = 0;
    gTouchPanelSdkState.calibrationEnabled = 0;
    gTouchPanelSdkState.busyRequestFlags = 0;
    gTouchPanelSdkState.requestErrorFlags = 0;
    while (PXI_IsCallbackReady(6, 1) == 0) {
    }
    PXI_SetFifoRecvCallback(6, TPi_TpCallback);
}
