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

extern u32 ItemMenu_AdjustEquipmentCostTotal(u32 costDelta);
extern void UiWindow_AdjustAnimatedNumberByKind(s32 a, u32 b, u32 c);

void ItemMenu_AnimateEquipmentCostAdjustment(u32 costDelta)
{
    u32 previousTotal = ItemMenu_AdjustEquipmentCostTotal(costDelta);
    UiWindow_AdjustAnimatedNumberByKind(3, gItemMenuControlStateStorage.equipmentCostTotal - previousTotal, previousTotal);
}
