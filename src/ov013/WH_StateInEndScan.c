#include "types.h"

extern void WH_StateOutEndScan(void);
extern void WH_SetError(s32 a);
extern s32 WM_EndScan(void *f);

s32 WH_StateInEndScan(void)
{
    s32 r = WM_EndScan(WH_StateOutEndScan);
    if (r == 2) return 1;
    WH_SetError(r);
    return 0;
}
