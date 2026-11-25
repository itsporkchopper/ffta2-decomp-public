#include "types.h"

extern void WH_StateOutEndParent(void);
extern void WH_SetError(s32 a);
extern s32 WM_EndParent(void *f);

s32 WH_StateInEndParent(void)
{
    s32 r = WM_EndParent(WH_StateOutEndParent);
    if (r == 2) return 1;
    WH_SetError(r);
    return 0;
}
