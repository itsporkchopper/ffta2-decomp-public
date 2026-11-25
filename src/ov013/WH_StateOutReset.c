#include "types.h"

extern void WH_ChangeSysState(s32 a);
extern void WH_SetError(s32 a);

void WH_StateOutReset(u8 *a)
{
    if (*(u16 *)(a + 2) != 0) {
        WH_ChangeSysState(9);
        WH_SetError(*(u16 *)(a + 2));
        return;
    }
    WH_ChangeSysState(1);
}
