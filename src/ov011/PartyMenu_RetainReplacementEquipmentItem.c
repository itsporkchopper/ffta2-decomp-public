#include "types.h"

extern void ItemMenu_RetainEquipmentItemState(u32);
extern s32 ItemMenu_GetBuyPrice(u32);
extern void ItemMenu_AnimateEquipmentCostAdjustment(s32);

void PartyMenu_RetainReplacementEquipmentItem(void *a, u32 b) {
    if (b >= 1 && b <= 0x19b) {
        ItemMenu_RetainEquipmentItemState(b);
        ItemMenu_AnimateEquipmentCostAdjustment(ItemMenu_GetBuyPrice(b));
    }
}
