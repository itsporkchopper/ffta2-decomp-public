#include "types.h"

typedef struct { u8 pad[0x24]; u8 lo : 4; u8 f : 1; } E;
typedef struct { u16 f0; u16 baseSellPrice; } R;
extern E *ItemData_GetRecord(u32);
extern R *SystemData_GetExtendedItemRecord(u32);

s32 ItemMenu_CanSellItem(u32 itemId)
{
    s32 inRange;
    if (itemId != 0 && itemId < 0x19c) inRange = 1; else inRange = 0;
    if (inRange != 0) {
        E *itemRecord = ItemData_GetRecord(itemId);
        if (itemRecord != 0) {
            if (itemRecord->f == 1) return 1;
        }
        return 0;
    }
    if (itemId >= 0x1af && itemId < 0x1af + 0xcc) inRange = 1; else inRange = 0;
    if (inRange != 0) {
        R *extendedItemRecord = SystemData_GetExtendedItemRecord(itemId);
        if (extendedItemRecord != 0) {
            if (extendedItemRecord->baseSellPrice == 0) return 0;
        }
        return 1;
    }
    return 1;
}
