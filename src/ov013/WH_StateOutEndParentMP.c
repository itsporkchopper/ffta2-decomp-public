#include "types.h"

extern void WH_SetError(s32 a);
extern s32 WH_StateInEndParent(void);
extern void WirelessManager_Reset(void);

void WH_StateOutEndParentMP(u8 *a)
{
    u16 v = *(u16 *)(a + 2);
    if (v != 0) {
        WH_SetError(v);
        WirelessManager_Reset();
        return;
    }
    if (WH_StateInEndParent() != 0) return;
    WirelessManager_Reset();
}
