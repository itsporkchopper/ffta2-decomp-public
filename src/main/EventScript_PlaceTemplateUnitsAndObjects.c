#include "types.h"

typedef struct {
    u8 pad0[0xa];
    u8 tileX, tileY, direction;
    u8 pad0d[0x3a - 0xd];
    u8 p0 : 2;
    u8 skipBattlePlacement : 1;
    u8 createInRoster : 1;
    u8 pad3b[0x3c - 0x3b];
} EventUnitCreationTemplateView;

extern s32 ResourceLoad_GetEntryDataHeader(void);
extern EventUnitCreationTemplateView *ResourceLoad_GetEntryTemplateData(void);
extern s32 EventScript_GetEntryDataHeaderValue(s32 headerValueSelector);
extern s32 Unit_FindOrCreateFromEventTemplate(u32 eventTemplateIndex, u32 creationFlags, u32 tileX, u32 tileY, u32 direction);
extern void BattleMapObject_CreateFromPackedEntryTable(s32 entryDataHeader);

#pragma opt_common_subs off
#pragma opt_loop_invariants off
s32 EventScript_PlaceTemplateUnitsAndObjects(u32 creationFlags)
{
    s32 entryDataHeader;
    EventUnitCreationTemplateView *eventTemplate;
    s32 i;
    s32 templateCount;
    s32 unitCreationAttempted;

    entryDataHeader = ResourceLoad_GetEntryDataHeader();
    eventTemplate = ResourceLoad_GetEntryTemplateData();
    unitCreationAttempted = 0;
    if (entryDataHeader == 0 || eventTemplate == 0) {
        return 0;
    }
    templateCount = EventScript_GetEntryDataHeaderValue(2);
    i = 0;
    goto cond;
body:
    if ((creationFlags & 0x3f) == 0) {
        if (eventTemplate->skipBattlePlacement) goto next;
    } else {
        if (eventTemplate->createInRoster == 0) goto next;
    }
    Unit_FindOrCreateFromEventTemplate((u8)i, creationFlags, eventTemplate->tileX, eventTemplate->tileY, eventTemplate->direction);
    unitCreationAttempted = 1;
next:
    i++;
    eventTemplate++;
cond:
    if (i < templateCount) goto body;
    if (unitCreationAttempted != 0 && (creationFlags & 0x3f) == 0) {
        BattleMapObject_CreateFromPackedEntryTable(entryDataHeader);
    }
    return unitCreationAttempted;
}
