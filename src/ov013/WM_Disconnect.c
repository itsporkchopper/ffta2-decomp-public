#include "types.h"

typedef struct { u8 p0[0x4]; u8 *f4; } S;

extern S *WMi_GetSystemWork(void);
extern s32 WMi_CheckStateEx(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f);
extern void DC_InvalidateRange(void *p, u32 n);
extern void WMi_SetCallbackTable(s32 a, s32 b);
extern s32 WMi_SendCommand(s32 a, s32 b, s32 c);

s32 WM_Disconnect(s32 a, u32 b)
{
    S *s;
    s32 r;
    u16 t;

    s = WMi_GetSystemWork();
    r = WMi_CheckStateEx(5, 7, 9, 8, 10, 11);
    if (r != 0) {
        return r;
    }
    t = *(u16 *)s->f4;
    if (t == 7 || t == 9) {
        if (b < 1 || b > 15) {
            return 6;
        }
        DC_InvalidateRange(s->f4 + 0x182, 2);
        if (!(*(u16 *)(s->f4 + 0x182) & (1 << b))) {
            return 7;
        }
    } else if (b != 0) {
        return 6;
    }
    WMi_SetCallbackTable(0xd, a);
    r = WMi_SendCommand(0xd, 1, 1 << b);
    if (r == 0) {
        r = 2;
    }
    return r;
}
