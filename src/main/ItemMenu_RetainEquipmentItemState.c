#include "types.h"

typedef struct { u8 pad[0x24]; u8 pad0 : 5; u8 b5 : 1; } Ent;
extern u8 gItemMenuEquipmentItemState[];
extern Ent *ItemData_GetRecord(u32 a);
extern void ItemMenu_SetItemListingFlag(u32 a, s32 b);
extern s32 func_0210a4d8(u32 a);
extern void func_0210a534(u32 a, s32 b);

void ItemMenu_RetainEquipmentItemState(u32 a)
{
    u32 c = gItemMenuEquipmentItemState[a] & 0x3f;
    Ent *o = ItemData_GetRecord(a);
    u8 n = c + 1;
    gItemMenuEquipmentItemState[a] = (gItemMenuEquipmentItemState[a] & 0xc0) | (n & 0x3f);
    if (o->b5 == 1) {
        ItemMenu_SetItemListingFlag(a, 0);
        gItemMenuEquipmentItemState[a] |= 0x40;
    }
    if (func_0210a4d8(a) == 0) return;
    func_0210a534(a, 0);
    gItemMenuEquipmentItemState[a] |= 0x80;
}
