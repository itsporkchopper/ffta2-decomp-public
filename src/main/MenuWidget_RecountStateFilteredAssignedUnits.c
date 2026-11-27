#include "types.h"
extern struct { s8 b0; u8 pad; s16 h2; u16 h4; } gMenuWidgetEntryResultCountersAndLastEntryId;
extern u8 *UnitRoster_GetArray(void);
extern u32 Unit_GetProperty(u8 *, s32);
extern void *MenuWidget_GetSavedEntryRecord(u32);
extern s32 MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(void *);
static inline s32 z6(u8 *p) { return Unit_GetProperty(p, 6) == 0; }
static inline s32 t8(u8 *p) { return (Unit_GetProperty(p, 8) & 0x20) != 0; }
void MenuWidget_RecountStateFilteredAssignedUnits(void)
{
    u8 *p;
    s32 i;
    u32 v;
    p = UnitRoster_GetArray();
    gMenuWidgetEntryResultCountersAndLastEntryId.b0 = 0;
    i = 0;
    goto cond;
body:
    if (z6(p)) goto next;
    if (t8(p)) goto next;
    v = (u16)Unit_GetProperty(p, 0x12);
    if (v == 0) goto next;
    if (MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(MenuWidget_GetSavedEntryRecord(v)) != 0) gMenuWidgetEntryResultCountersAndLastEntryId.b0++;
next:
    i++;
    p += 0x11c;
cond:
    if (i < 0x18) goto body;
}
