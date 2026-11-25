#include "types.h"

extern s32 func_ov013_021361e8(void);
extern void WMi_SetCallbackTable(s32 a, s32 b);
extern s32 WMi_SendCommand(s32 a, s32 b);

s32 WM_Reset(s32 a)
{
    s32 r;

    r = func_ov013_021361e8();
    if (r != 0) {
        return r;
    }
    WMi_SetCallbackTable(1, a);
    r = WMi_SendCommand(1, 0);
    if (r == 0) {
        r = 2;
    }
    return r;
}
