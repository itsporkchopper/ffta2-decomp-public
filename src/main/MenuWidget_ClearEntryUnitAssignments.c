#include "types.h"
typedef struct { u8 p[0xa]; u16 f0 : 1; u16 f1 : 1; u16 f2 : 7; u16 entryAssigned : 1; u16 f10 : 6; u8 q[0xc]; u16 assignedEntryId; } EntryAssignedUnitView;
extern void *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern s32 UnitList_CollectUnits(u32 mode, u32 selectionArgument, EntryAssignedUnitView **out, u32 max);
extern void MenuWidget_RecountStateFilteredAssignedUnits(void);
void MenuWidget_ClearEntryUnitAssignments(u32 entryId)
{
    EntryAssignedUnitView *assignedUnits[6];
    s32 assignedUnitCount, i, z;
    MenuWidget_GetSavedEntryRecord(entryId);
    assignedUnitCount = UnitList_CollectUnits(1, entryId, assignedUnits, 6);
    i = z = 0;
    goto c;
b:
    assignedUnits[i]->assignedEntryId = z;
    assignedUnits[i]->entryAssigned = 0;
    assignedUnits[i]->f1 = 0;
    i++;
c:
    if (i < assignedUnitCount) goto b;
    MenuWidget_RecountStateFilteredAssignedUnits();
}
