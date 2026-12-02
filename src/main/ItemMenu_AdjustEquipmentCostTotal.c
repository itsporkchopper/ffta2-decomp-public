#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u32 *f8;
    u32 fc;
    u8 f10;
    u8 f11;
    u8 f12;
    u8 pad13;
    u32 f14;
    u32 pad18;
    u32 pad1c;
    u32 f20;
    u32 f24;
    u32 equipmentCostTotal;
} ItemMenuControlAccess;

extern ItemMenuControlAccess gItemMenuControlStateStorage;

extern void ItemMenu_StartEquipmentCostColorUpdateTask(void);

u32 ItemMenu_AdjustEquipmentCostTotal(u32 costDelta)
{
    u32 previousTotal = gItemMenuControlStateStorage.equipmentCostTotal;
    u32 adjustedTotal = previousTotal + costDelta;
    gItemMenuControlStateStorage.equipmentCostTotal = adjustedTotal;
    if (adjustedTotal > 99999999) gItemMenuControlStateStorage.equipmentCostTotal = 99999999;
    ItemMenu_StartEquipmentCostColorUpdateTask();
    return previousTotal;
}
