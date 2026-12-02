#pragma opt_lifetimes off
#include "types.h"
void UnitActor_SelectNextStatusIcon(u8 *selectedStatusFlag, u32 *statusFlagBits)
{
    s32 i; u32 start;
    start = *selectedStatusFlag; i = start;
    if (statusFlagBits[0] == 0 && statusFlagBits[1] == 0 && statusFlagBits[2] == 0) {
        return;
    }
    i = (u8)(i + 1);
    if (i == 0x49) {
        i = 0;
    }
    goto cond;
body:
    if (statusFlagBits[(u8)(i >> 5)] & (1u << (i & 0x1f))) {
        goto done;
    }
    i = (u8)(i + 1);
    if (i == 0x49) {
        i = 0;
    }
cond:
    if (i != start) {
        goto body;
    }
done:
    *selectedStatusFlag = i;
}
