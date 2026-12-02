#include "entry_data.h"

extern u32 MenuWidget_GetSavedEntryStateOrder(u32 entryId);
extern u32 MenuWidget_GetSavedEntryDisplayValue(u32 entryId);

s32 MenuWidget_GetHalfwordContentSortKey(u32 entryId, u32 presetCode, u32 sortMode)
{
    s32 sortKey = 0;
    MenuEntryDefinition *entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    switch (sortMode) {
    case 1:
        sortKey = 0xff - MenuWidget_GetSavedEntryStateOrder(entryId);
        switch (entryDefinition->entryKind) {
        case 1:
            sortKey = -2;
            break;
        case 4:
            sortKey = -1;
            break;
        }
        break;
    case 3:
        switch (presetCode) {
        case 1:
        case 2:
        case 6:
            sortKey = entryDefinition->durationDays;
            break;
        default:
            sortKey = MenuWidget_GetSavedEntryDisplayValue(entryId);
            break;
        }
        break;
    case 4:
        sortKey = entryDefinition->unk_02;
        break;
    case 5:
        sortKey = entryDefinition->requiredAmountUnits;
        break;
    }
    return sortKey;
}
