#include "types.h"

extern u32 SaveData_GetByteVariable(u32 variableIndex);

u32 ItemMenu_GetEquipmentRowIndicatorFlag(u32 itemId)
{
    u32 flagByte = SaveData_GetByteVariable((u16)(((s32)itemId >> 3) + 1 + 0x200));
    s32 itemIdInRange;
    if (itemId != 0 && itemId < 0x19c) itemIdInRange = 1; else itemIdInRange = 0;
    if (itemIdInRange == 0) return 0;
    {
        u32 one = 1;
        if (!(flagByte & (one << (itemId & 7)))) one = 0;
        return one;
    }
}
