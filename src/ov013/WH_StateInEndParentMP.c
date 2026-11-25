#include "types.h"

extern void WH_StateOutEndParentMP(void);
extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 WM_EndMP(void *f);

s32 WH_StateInEndParentMP(void)
{
    s32 r;
    WH_ChangeSysState(3);
    r = WM_EndMP(WH_StateOutEndParentMP);
    if (r == 2) return 1;
    WH_SetError(r);
    return 0;
}
