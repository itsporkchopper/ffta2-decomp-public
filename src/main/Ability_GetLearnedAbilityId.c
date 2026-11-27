#include "types.h"
typedef struct { u8 p0[0x20]; u32 lo:4; u32 f:1; u32 hi:27; u8 p1[0xe]; u16 h; } S;
extern S *AbilityData_GetRecord(void);
u32 Ability_GetLearnedAbilityId(void)
{
    S *s = AbilityData_GetRecord();
    if (s->f) return s->h;
    return 0;
}
