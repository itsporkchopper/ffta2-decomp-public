#include "unit.h"

extern void *Unit_GetProperty(Unit *unit, s32 propertyId);
extern s32 Unit_AdvanceGrowthStage(Unit *unit);

s32 Unit_AddGrowthProgress(Unit *unit, u32 progress)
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
        unit->experience = progress;
    }
    return 0;
}
