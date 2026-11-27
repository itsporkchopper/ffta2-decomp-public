#include "types.h"

extern struct { u32 pad[8]; u32 f20; } gItemMenuControlStateStorage;

void ItemMenu_SetEquipmentListState(u32 a)
{
    gItemMenuControlStateStorage.f20 = a;
}
