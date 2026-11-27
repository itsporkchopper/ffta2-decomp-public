#include "types.h"
typedef struct { u8 p0[0xb]; u8 b; u8 p1[0x14]; u32 lo:19; u32 f:1; } S;
extern S *AbilityData_GetRecord(void);
BOOL Ability_SkipsTargetTileOccupantRequirement(void)
{
    S *s = AbilityData_GetRecord();
    u32 v;
    if (s->f) goto yes;
    v = s->b;
    if (v != 2 && v != 1 && v != 6 && v != 0x10 && v != 0x11 && v != 5 && v != 9 && v != 10 && v != 11 && v != 15 && v != 4) goto no;
yes:
    return 1;
no:
    return 0;
}
