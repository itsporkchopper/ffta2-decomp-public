#include "types.h"

typedef struct { u8 p0[4]; u8 *f4; } S;

extern S *WMi_GetSystemWork(void);
extern s32 WMi_CheckStateEx(s32 a, s32 b, s32 c);
extern void DC_InvalidateRange(void *p, u32 n);
extern void WMi_SetCallbackTable(s32 a, s32 b);
extern s32 WMi_SendCommand(s32 a, s32 b);

s32 WM_EndMP(s32 a)
{
    S *s;
    s32 r;

    s = WMi_GetSystemWork();
    r = WMi_CheckStateEx(2, 9, 10);
    if (r != 0) {
        return r;
    }
    DC_InvalidateRange(s->f4 + 0xc, 4);
    if (*(u32 *)(s->f4 + 0xc) == 0) {
        return 3;
    }
    WMi_SetCallbackTable(0x10, a);
    r = WMi_SendCommand(0x10, 0);
    if (r == 0) {
        r = 2;
    }
    return r;
}
