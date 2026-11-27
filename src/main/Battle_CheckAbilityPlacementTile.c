#include "types.h"

extern s32 Unit_IsTileTraversable(s32 a, s32 b, s8 c);
extern s32 Ability_CheckTileRequirement(s32 a, s32 b, s32 c, s32 d);

s32 Battle_CheckAbilityPlacementTile(s32 a, s32 b, s32 c, s32 d)
{
    if (Unit_IsTileTraversable(a, (s8)c, (s8)d) == 0) {
        return 0;
    }
    return Ability_CheckTileRequirement(a, b, c, d) != 0;
}
