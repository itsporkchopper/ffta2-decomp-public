#include "types.h"
extern u8 SaveData_GetByteVariable(u32 variableIndex);
extern void SaveData_SetByteVariable(u32 variableIndex, u32 value);
void ItemMenu_SetEquipmentRowIndicatorFlag(s32 itemId, s32 enabled)
{
    u16 flagByteIndex = (itemId >> 3) + 1 + 0x200;
    u8 flagByte = SaveData_GetByteVariable(flagByteIndex);
    s32 itemIdInRange;
    if (itemId != 0 && (u32)itemId < 0x19c) itemIdInRange = 1; else itemIdInRange = 0;
    if (itemIdInRange == 0) return;
    if (enabled != 0) flagByte |= 1 << (itemId & 7);
    else flagByte &= ~(1 << (itemId & 7));
    SaveData_SetByteVariable(flagByteIndex, flagByte);
}
