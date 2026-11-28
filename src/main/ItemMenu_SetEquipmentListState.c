#include "types.h"

extern struct { u32 pad[8]; u32 f20; } gItemMenuControlStateStorage;

void ItemMenu_SetEquipmentListState(u32 equipmentListState)
{
    gItemMenuControlStateStorage.f20 = equipmentListState;
}
