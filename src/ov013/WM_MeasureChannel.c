#include "types.h"

typedef struct { u16 f0; u16 f2; u16 f4; u16 f6; u16 f8; } T;

extern u8 *WMi_GetSystemWork(void);
extern s32 WMi_CheckStateEx(s32 a, s32 b);
extern void WMi_SetCallbackTable(s32 a, s32 b);
extern s32 WMi_SendCommandDirect(T *t, s32 n);

s32 WM_MeasureChannel(s32 a, u16 b, u16 c, u16 d, u16 e)
{
    T t;
    s32 r;

    WMi_GetSystemWork();
    r = WMi_CheckStateEx(1, 2);
    if (r != 0) {
        return r;
    }
    WMi_SetCallbackTable(0x1e, a);
    t.f0 = 0x1e;
    t.f2 = b;
    t.f4 = c;
    t.f6 = d;
    t.f8 = e;
    r = WMi_SendCommandDirect(&t, 10);
    if (r == 0) {
        r = 2;
    }
    return r;
}
