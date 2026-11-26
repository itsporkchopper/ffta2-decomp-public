#include "types.h"
extern u32 *SystemData_GetTable(s32 n);
u32 *SystemData_GetRAbilityEntry(s32 i)
{
    u32 *t = SystemData_GetTable(6);
    if (t == 0) return 0;
    if (i < 0x336) i = 0x336;
    else if (i > 0x336 + 0x1c) i = 0x336 + 0x1c;
    return &t[i - 0x336];
}
