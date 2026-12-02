#include "types.h"

extern struct { u32 pad[8]; u32 equipmentListState; } gItemMenuControlStateStorage;

void ItemMenu_SetEquipmentListState(u32 equipmentListState)
{
    gItemMenuControlStateStorage.equipmentListState = equipmentListState;
}
