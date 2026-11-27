#include "types.h"

extern struct { u32 pad[8]; u32 f20; } data_02132410;

void ItemMenu_SetEquipmentListState(u32 a)
{
    data_02132410.f20 = a;
}
