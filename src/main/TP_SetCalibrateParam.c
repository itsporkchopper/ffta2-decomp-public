#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    s32 xOrigin, xDotSize, xDotSizeReciprocal, yOrigin, yDotSize, yDotSizeReciprocal;
    u16 calibrationEnabled;
} TouchPanelSdkState;

typedef struct { s16 xOrigin, yOrigin, xDotSize, yDotSize; } TPCalibrateParam;

extern TouchPanelSdkState gTouchPanelSdkState;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32);

static inline void setdiv(u32 numerator, u32 denominator)
{
    *(vu16 *)0x4000280 = 0;
    *(vu32 *)0x4000290 = numerator;
    *(volatile u64 *)0x4000298 = denominator;
}
static inline void waitdiv(void)
{
    while (*(vu16 *)0x4000280 & 0x8000) {
    }
}
static inline s32 divres(void)
{
    waitdiv();
    return *(volatile s32 *)0x40002a0;
}
void TP_SetCalibrateParam(TPCalibrateParam *calibrationParameters)
{
    u32 savedInterruptState;
    if (calibrationParameters == 0) {
        gTouchPanelSdkState.calibrationEnabled = 0;
        return;
    }
    savedInterruptState = OS_DisableInterrupts();
    if (calibrationParameters->xDotSize != 0) {
        setdiv(0x10000000, (u32)calibrationParameters->xDotSize);
        gTouchPanelSdkState.xOrigin = calibrationParameters->xOrigin;
        gTouchPanelSdkState.xDotSize = calibrationParameters->xDotSize;
        gTouchPanelSdkState.xDotSizeReciprocal = divres();
    } else {
        gTouchPanelSdkState.xOrigin = 0;
        gTouchPanelSdkState.xDotSize = 0;
        gTouchPanelSdkState.xDotSizeReciprocal = 0;
    }
    if (calibrationParameters->yDotSize != 0) {
        setdiv(0x10000000, (u32)calibrationParameters->yDotSize);
        gTouchPanelSdkState.yOrigin = calibrationParameters->yOrigin;
        gTouchPanelSdkState.yDotSize = calibrationParameters->yDotSize;
        gTouchPanelSdkState.yDotSizeReciprocal = divres();
    } else {
        gTouchPanelSdkState.yOrigin = 0;
        gTouchPanelSdkState.yDotSize = 0;
        gTouchPanelSdkState.yDotSizeReciprocal = 0;
    }
    OS_RestoreInterrupts(savedInterruptState);
    gTouchPanelSdkState.calibrationEnabled = 1;
}
