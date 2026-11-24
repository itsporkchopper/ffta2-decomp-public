#include "types.h"

extern void *Unit_GetProperty(u8 *p, s32 n);
extern s32 Unit_AdvanceGrowthStage(u8 *p);

s32 Unit_AddGrowthProgress(u8 *unit, u32 progress)
{
    if (unit != 0 && (s32)progress > 0) {
        progress = (progress + Unit_GetProperty(unit, 15));
        goto cond;
    body:
        if (Unit_AdvanceGrowthStage(unit) == 0) {
            progress = 99;
            goto fin;
        }
        progress -= 100;
    cond:
        if (progress > 99) goto body;
    fin:
        if (progress > 99) progress = 99;
        unit[0x1b] = progress;
    }
    return 0;
}
