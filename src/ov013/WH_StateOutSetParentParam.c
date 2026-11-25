#include "types.h"

extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);
extern s32 WH_StateInStartParent(void);

void WH_StateOutSetParentParam(u8 *a)
{
    if (*(u16 *)(a + 2) != 0) {
        WH_SetError(*(u16 *)(a + 2));
        WH_ChangeSysState(9);
        return;
    }
    if (WH_StateInStartParent() != 0) return;
    WH_ChangeSysState(9);
}
