#include "unit.h"
extern s32 EventScript_IsEntryResultRosterFallbackRequested(void);
extern void EventScript_SetEntryResultRosterFallbackRequested(s32);
extern s32 UnitList_CollectUnits(u32, u32, void *, u32);
extern Unit *UnitRoster_GetArray(void);
extern u32 Unit_GetProperty(void *, u32);
static inline s32 z6(void *unit) { return Unit_GetProperty(unit, 6) == 0; }
static inline s32 f2(void *unit) { return (Unit_GetProperty(unit, 8) & 2) != 0; }
#pragma opt_lifetimes off
#pragma opt_common_subs off
void *UiWindow_SelectEntryResultUnit(s32 entryId, s32 ignoreRosterFallbackRequest)
{
    s32 a = entryId;
    u32 entryUnits[6];
    s32 entryUnitCount = -1;
    Unit *unit = 0;
    if (ignoreRosterFallbackRequest == 0) {
        if (EventScript_IsEntryResultRosterFallbackRequested() != 0) {
            entryUnitCount = 0;
            EventScript_SetEntryResultRosterFallbackRequested(entryUnitCount);
        }
    }
    if (entryUnitCount == -1) {
        entryUnitCount = UnitList_CollectUnits(1, a, entryUnits, 6);
    }
    a = 0;
    if (entryUnitCount == 0) {
        unit = UnitRoster_GetArray();
        goto c1;
b1:
        if (z6(unit) != 0) goto nx;
        if (Unit_GetProperty(unit, 4) == 1) goto done;
nx:
        a++;
        unit++;
c1:
        if (a < 0x18) goto b1;
done:
        if (a < 0x18) return unit;
        return 0;
    }
    goto c2;
b2:
    if (f2((void *)entryUnits[a]) != 0) {
        unit = (Unit *)entryUnits[a];
        goto fin;
    }
    a++;
c2:
    if (a < entryUnitCount) goto b2;
fin:
    if (unit == 0) unit = (Unit *)entryUnits[0];
    return unit;
}
