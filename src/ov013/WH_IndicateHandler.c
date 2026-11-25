#include "types.h"

extern void WH_ChangeSysState(s32 a);
extern void OS_Terminate(void);

void WH_IndicateHandler(u8 *a)
{
    if (*(u16 *)(a + 2) != 8) return;
    WH_ChangeSysState(9);
    OS_Terminate();
}
