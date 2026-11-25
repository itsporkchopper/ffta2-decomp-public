#include "types.h"

extern void WH_ChangeSysState(s32 a);
extern s32 WM_End(void *f);
extern void WH_StateOutEnd(void);

s32 WH_End(void)
{
    WH_ChangeSysState(3);
    if (WM_End(WH_StateOutEnd) == 2) return 1;
    WH_ChangeSysState(9);
    return 0;
}
