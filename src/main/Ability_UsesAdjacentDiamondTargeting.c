#include "types.h"
typedef struct { u8 p0[0xb]; u8 b; u8 c; u8 p1[0x12]; u32 pad:1; u32 f:1; } S;
extern S *AbilityData_GetRecord(void);
BOOL Ability_UsesAdjacentDiamondTargeting(void) {
    S *s = AbilityData_GetRecord();
    if (s->b == 0 && s->f == 0 && s->c == 1) return 1;
    return 0;
}
