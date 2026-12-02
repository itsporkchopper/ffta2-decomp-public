#include "unit.h"
extern struct { s8 stateFilteredAssignedUnitCount; u8 pad; s16 h2; u16 h4; } gMenuWidgetEntryResultCountersAndLastEntryId;
extern Unit *UnitRoster_GetArray(void);
extern u32 Unit_GetProperty(Unit *, s32);
extern void *MenuWidget_GetSavedEntryRecord(u32);
extern s32 MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(void *);
static inline s32 z6(Unit *unit) { return Unit_GetProperty(unit, 6) == 0; }
static inline s32 t8(Unit *unit) { return (Unit_GetProperty(unit, 8) & 0x20) != 0; }
void MenuWidget_RecountStateFilteredAssignedUnits(void)
{
    Unit *unit;
    s32 i;
    u32 entryId;
    unit = UnitRoster_GetArray();
    gMenuWidgetEntryResultCountersAndLastEntryId.stateFilteredAssignedUnitCount = 0;
    i = 0;
    goto cond;
body:
    if (z6(unit)) goto next;
    if (t8(unit)) goto next;
    entryId = (u16)Unit_GetProperty(unit, 0x12);
    if (entryId == 0) goto next;
    if (MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(MenuWidget_GetSavedEntryRecord(entryId)) != 0) gMenuWidgetEntryResultCountersAndLastEntryId.stateFilteredAssignedUnitCount++;
next:
    i++;
    unit++;
cond:
    if (i < 0x18) goto body;
}
