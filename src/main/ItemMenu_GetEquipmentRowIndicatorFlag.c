#include "types.h"

extern u32 SaveData_GetByteVariable(u32 a);

u32 ItemMenu_GetEquipmentRowIndicatorFlag(u32 a)
{
    u32 r = SaveData_GetByteVariable((u16)(((s32)a >> 3) + 1 + 0x200));
    s32 ok;
    if (a != 0 && a < 0x19c) ok = 1; else ok = 0;
    if (ok == 0) return 0;
    {
        u32 one = 1;
        if (!(r & (one << (a & 7)))) one = 0;
        return one;
    }
}
