#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

typedef struct {
    u16 h0;
    u8 pad2[0x10];
    u8 b12;
    u8 pad13[0x11];
    u8 a0 : 1;
    u8 a1 : 1;
    u8 a2 : 1;
    u8 a3 : 1;
    u8 a4 : 1;
    u8 a5 : 1;
    u8 a6 : 1;
    u8 a7 : 1;
    u8 c0 : 1;
    u8 c1 : 1;
    u8 c2 : 1;
    u8 c3 : 1;
    u8 c4 : 1;
} ItemRecordView;

extern ItemRecordView *ItemData_GetRecord(u32 h);

s32 Unit_CheckAbilityEquipmentRequirement(u8 *unit, u32 equipmentRequirement)
{
    s32 i;
    ItemRecordView *itemRecord;
    u32 v;

    if (equipmentRequirement == 0 || equipmentRequirement == 0x80) {
        return 1;
    }
    i = 0;
    goto cond;
body:
    {
        u16 equippedItemId = *(u16 *)(unit + 0x44 + i * 2);
        if (equippedItemId == 0) goto next;
        itemRecord = ItemData_GetRecord(equippedItemId);
        if (equipmentRequirement == 0x87) {
            if (itemRecord->b12 >= 0x45 && itemRecord->b12 <= 0x51) {
                return 2;
            }
        }
        if (itemRecord->h0 == equipmentRequirement) {
            return 1;
        }
        if ((equipmentRequirement & 0x80) == 0) goto next;
        v = 0;
        switch (equipmentRequirement - 0x81) {
        case 0: v = itemRecord->a7; break;
        case 1: v = itemRecord->c0; break;
        case 2: v = itemRecord->c1; break;
        case 3: v = itemRecord->c2; break;
        case 4: v = itemRecord->c3 + itemRecord->a7; break;
        case 5: v = itemRecord->c4; break;
        }
        if (v != 0) {
            return 1;
        }
    }
next:
    i++;
cond:
    if (i < 5) goto body;
    return 0;
}
