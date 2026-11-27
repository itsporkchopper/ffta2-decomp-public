#include "types.h"

extern struct { u32 pad[8]; u32 f20; } gItemMenuControlStateStorage;

u32 ItemMenu_GetEquipmentListState(void)
{
    return gItemMenuControlStateStorage.f20;
}
