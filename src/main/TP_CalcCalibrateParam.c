#include "types.h"

typedef struct {
    s16 x0;
    s16 y0;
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

BOOL TP_CalcCalibrateParam(TPCalibrateParam *calibrate, u16 raw_x1, u16 raw_y1, u16 dx1, u16 dy1, u16 raw_x2, u16 raw_y2, u16 dx2, u16 dy2)
{
    s32 rx_width, dx_width, ry_width, dy_width;
    s32 tmp32;
    u32 enabled;

    if (raw_x1 >= 0x1000 || raw_y1 >= 0x1000 || raw_x2 >= 0x1000 || raw_y2 >= 0x1000) {
        return TRUE;
    }
    if (dx1 >= 0x100 || dx2 >= 0x100 || dy1 >= 0xc0 || dy2 >= 0xc0) {
        return TRUE;
    }
    if (dx1 == dx2 || dy1 == dy2 || raw_x1 == raw_x2 || raw_y1 == raw_y2) {
        return TRUE;
    }

    enabled = OS_DisableInterrupts();

    rx_width = raw_x1 - raw_x2;
    dx_width = dx1 - dx2;

    CP_SetDiv32_32((u32)rx_width << 8, (u32)dx_width);
    ry_width = raw_y1 - raw_y2;
    dy_width = dy1 - dy2;
    CP_WaitDiv();
    tmp32 = CP_GetDivResult32();
    CP_SetDiv32_32((u32)ry_width << 8, (u32)dy_width);

    if (tmp32 >= 0x8000 || tmp32 < -0x8000) {
        OS_RestoreInterrupts(enabled);
        return TRUE;
    }
    calibrate->xDotSize = (s16)tmp32;
    tmp32 = ((s32)(raw_x1 + raw_x2) << 8) - calibrate->xDotSize * (dx1 + dx2);
    tmp32 = (s16)((tmp32 << 2) >> 9);
    if (tmp32 >= 0x8000 || tmp32 < -0x8000) {
        OS_RestoreInterrupts(enabled);
        return TRUE;
    }
    calibrate->x0 = (s16)tmp32;

    CP_WaitDiv();
    tmp32 = CP_GetDivResult32();
    OS_RestoreInterrupts(enabled);

    if (tmp32 >= 0x8000 || tmp32 < -0x8000) {
        return TRUE;
    }
    calibrate->yDotSize = (s16)tmp32;
    tmp32 = ((s32)(raw_y1 + raw_y2) << 8) - calibrate->yDotSize * (dy1 + dy2);
    tmp32 = (s16)((tmp32 << 2) >> 9);
    if (tmp32 >= 0x8000 || tmp32 < -0x8000) {
        return TRUE;
    }
    calibrate->y0 = (s16)tmp32;
    return FALSE;
}
