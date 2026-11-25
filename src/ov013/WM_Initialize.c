#include "types.h"

typedef struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; } S;

extern s32 WM_Init(s32 a, s32 b);
extern void WMi_SetCallbackTable(s32 a, s32 b);
extern S *WMi_GetSystemWork(void);
extern s32 WMi_SendCommand(s32 a, s32 b, u32 c, u32 d, u32 e);

s32 WM_Initialize(s32 a, s32 b, s32 c)
{
    S *s;
    s32 r;

    r = WM_Init(a, c);
    if (r != 0) {
        return r;
    }
    WMi_SetCallbackTable(0, b);
    s = WMi_GetSystemWork();
    r = WMi_SendCommand(0, 3, s->f0, s->f4, s->f10);
    if (r == 0) {
        r = 2;
    }
    return r;
}
