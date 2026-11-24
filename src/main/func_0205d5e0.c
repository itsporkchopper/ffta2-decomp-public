#include "types.h"
extern u32 *Battle_GetUnitTable(void);
s32 func_0205d5e0(s32 i)
{
    u32 *t = Battle_GetUnitTable();
    s32 j = i + 1;
    goto cond;
body:
    if (t[j] != 0) return j;
    j++;
cond:
    if (j < 0x12) goto body;
    return -1;
}
