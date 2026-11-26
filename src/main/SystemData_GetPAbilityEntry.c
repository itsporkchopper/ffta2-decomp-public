#include "types.h"
extern u32 *SystemData_GetTable(s32 n);
u32 *SystemData_GetPAbilityEntry(s32 i)
{
    u32 *t = SystemData_GetTable(7);
    if (t == 0) return 0;
    if (i < 0x353) i = 0x353;
    else if (i > 0x353 + 0x27) i = 0x353 + 0x27;
    return &t[i - 0x353];
}
