#include "types.h"

typedef struct { u8 pad[4]; u8 battleSlotIndexPlusOne; } EntryPlacementUnitPrefixView;

s32 Battle_CompareEntryPlacementUnitsByBattleSlotIndex(EntryPlacementUnitPrefixView **leftUnitEntry, EntryPlacementUnitPrefixView **rightUnitEntry)
{
    return (*leftUnitEntry)->battleSlotIndexPlusOne - (*rightUnitEntry)->battleSlotIndexPlusOne;
}
