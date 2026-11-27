#include "types.h"
extern u8 SaveData_GetByteVariable(u32 a);
extern void SaveData_SetByteVariable(u32 a, u32 b);
void ItemMenu_SetEquipmentRowIndicatorFlag(s32 a, s32 on)
{
    u16 idx = (a >> 3) + 1 + 0x200;
    u8 r = SaveData_GetByteVariable(idx);
    s32 ok;
    if (a != 0 && (u32)a < 0x19c) ok = 1; else ok = 0;
    if (ok == 0) return;
    if (on != 0) r |= 1 << (a & 7);
    else r &= ~(1 << (a & 7));
    SaveData_SetByteVariable(idx, r);
}
