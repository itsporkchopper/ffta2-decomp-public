#include "types.h"
#pragma opt_propagation off

typedef struct {
    u32 f0;
    u32 f4;
    u8 *f8;
    u32 selectedUnit;
    u8 equipmentSlot;
    u8 f11;
    u8 f12;
    u8 pad13;
    u32 inputEnabled;
    u32 pad18;
    u32 pad1c;
    u32 f20;
    u32 f24;
} G;

extern G gItemMenuControlStateStorage;
extern struct { u32 f0; u32 categoryIndex; } gShopOverlaySlotId;
extern void ItemMenu_RunEquipmentList(void);
extern void Task_Create(s32 a, void *b, s32 c, s32 d);

void ItemMenu_RequestEquipmentList(u32 unit, u8 equipmentSlot)
{
    u32 one = 1;
    u32 savedCategoryIndex = ((volatile typeof(gShopOverlaySlotId) *)&gShopOverlaySlotId)->categoryIndex;
    gItemMenuControlStateStorage.f20 = one;
    if (savedCategoryIndex != 9) return;
    gItemMenuControlStateStorage.selectedUnit = unit;
    gItemMenuControlStateStorage.equipmentSlot = equipmentSlot;
    gItemMenuControlStateStorage.inputEnabled = 0;
    Task_Create(3, ItemMenu_RunEquipmentList, 0x1000, 0xaf);
}
