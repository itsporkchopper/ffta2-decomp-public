#include "types.h"
typedef struct { u8 p0[0xb]; u8 b; } S;
extern S *AbilityData_GetRecord(s32 a);
extern s32 Ability_HasEffectType2A(s32 a);
BOOL Ability_UsesUnitCenteredPlacementTiles(s32 a)
{
    S *s = AbilityData_GetRecord(a);
    if (Ability_HasEffectType2A(a) == 0) return 0;
    return s->b == 5;
}
