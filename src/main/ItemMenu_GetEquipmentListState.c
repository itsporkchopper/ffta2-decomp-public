#include "types.h"

extern struct { u32 pad[8]; u32 f20; } data_02132410;

u32 ItemMenu_GetEquipmentListState(void)
{
    return data_02132410.f20;
}
