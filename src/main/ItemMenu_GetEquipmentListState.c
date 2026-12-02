#include "types.h"

extern struct { u32 pad[8]; u32 equipmentListState; } gItemMenuControlStateStorage;

u32 ItemMenu_GetEquipmentListState(void)
{
    return gItemMenuControlStateStorage.equipmentListState;
}
