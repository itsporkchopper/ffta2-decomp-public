#include "types.h"
extern s32 Battle_BuildAbilityTileList(u8 *tilePairsOut, s32 unit, u16 weaponId, u16 abilityId, u32 flags, u8 sourceTileX, s32 sourceTileY, s8 targetTileX, s32 targetTileY);
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
BOOL Battle_IsTileInBothAbilityTileSets(s32 unit, u16 weaponId, u16 abilityId, u8 sourceTileX, s32 sourceTileY, s8 targetTileX, s32 targetTileY) {
    u8 targetTiles[0x200];
    s32 j = 0;
    s32 targetTileCount;
    s32 k;
    BOOL found;
    goto cj;
bj:
    targetTileCount = Battle_BuildAbilityTileList(targetTiles, unit, weaponId, abilityId, j, sourceTileX, sourceTileY, targetTileX, targetTileY);
    if (targetTileCount == 0) return 0;
    found = 0;
    k = 0;
    goto ck;
bk:
    if ((u8)targetTileX == targetTiles[k * 2] && (u8)targetTileY == (targetTiles + 1)[k * 2]) {
        found = 1;
        goto done;
    }
    k++;
ck:
    if (k < targetTileCount) goto bk;
done:
    if (found == 0) return 0;
    j++;
cj:
    if (j < 2) goto bj;
    return 1;
}
