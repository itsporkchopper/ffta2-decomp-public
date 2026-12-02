#include "types.h"

typedef struct {
    s16 xOrigin;
    s16 yOrigin;
    s16 xDotSize;
    s16 yDotSize;
} TPCalibrateParam;

extern u32 OS_DisableInterrupts(void);
extern u32 OS_RestoreInterrupts(u32);

static inline void CP_SetDiv32_32(u32 numer, u32 denom)
{
    *(vu16 *)0x4000280 = 0;
    *(vu32 *)0x4000290 = numer;
    *(u64 *)0x4000298 = denom;
}

static inline void CP_WaitDiv(void)
{
    while (*(vu16 *)0x4000280 & 0x8000) {
    }
}

static inline s32 CP_GetDivResult32(void)
{
    return *(volatile s32 *)0x40002a0;
}

BOOL TP_CalcCalibrateParam(TPCalibrateParam *calibrate, u16 rawX1, u16 rawY1, u16 displayX1, u16 displayY1, u16 rawX2, u16 rawY2, u16 displayX2, u16 displayY2)
{
    s32 rawWidthX, displayWidthX, rawWidthY, displayWidthY;
    s32 tmp32;
    u32 savedInterruptState;

    if (rawX1 >= 0x1000 || rawY1 >= 0x1000 || rawX2 >= 0x1000 || rawY2 >= 0x1000) {
        return TRUE;
    }
    if (displayX1 >= 0x100 || displayX2 >= 0x100 || displayY1 >= 0xc0 || displayY2 >= 0xc0) {
        return TRUE;
    }
    if (displayX1 == displayX2 || displayY1 == displayY2 || rawX1 == rawX2 || rawY1 == rawY2) {
        return TRUE;
    }

    savedInterruptState = OS_DisableInterrupts();

    rawWidthX = rawX1 - rawX2;
    displayWidthX = displayX1 - displayX2;

    CP_SetDiv32_32((u32)rawWidthX << 8, (u32)displayWidthX);
    rawWidthY = rawY1 - rawY2;
    displayWidthY = displayY1 - displayY2;
    CP_WaitDiv();
    tmp32 = CP_GetDivResult32();
    CP_SetDiv32_32((u32)rawWidthY << 8, (u32)displayWidthY);

    if (tmp32 >= 0x8000 || tmp32 < -0x8000) {
        OS_RestoreInterrupts(savedInterruptState);
        return TRUE;
    }
    calibrate->xDotSize = (s16)tmp32;
    tmp32 = ((s32)(rawX1 + rawX2) << 8) - calibrate->xDotSize * (displayX1 + displayX2);
    tmp32 = (s16)((tmp32 << 2) >> 9);
    if (tmp32 >= 0x8000 || tmp32 < -0x8000) {
        OS_RestoreInterrupts(savedInterruptState);
        return TRUE;
    }
    calibrate->xOrigin = (s16)tmp32;

    CP_WaitDiv();
    tmp32 = CP_GetDivResult32();
    OS_RestoreInterrupts(savedInterruptState);

    if (tmp32 >= 0x8000 || tmp32 < -0x8000) {
        return TRUE;
    }
    calibrate->yDotSize = (s16)tmp32;
    tmp32 = ((s32)(rawY1 + rawY2) << 8) - calibrate->yDotSize * (displayY1 + displayY2);
    tmp32 = (s16)((tmp32 << 2) >> 9);
    if (tmp32 >= 0x8000 || tmp32 < -0x8000) {
        return TRUE;
    }
    calibrate->yOrigin = (s16)tmp32;
    return FALSE;
}
