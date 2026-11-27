#include "types.h"

typedef struct { u32 f0; u8 pad4[0x4]; u8 w; u8 h; } S;
typedef struct { u8 tileX, tileY; } TileCoordinateBytePair;

extern s32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern s32 Unit_GetFootprintTiles(u8 *tileCoordinatesOut, u32 unit, u32 anchorTileX, u32 anchorTileY);
extern s32 Battle_BuildAbilityTileList(u8 *tilePairsOut, u32 actingUnit, u32 weaponId, u32 abilityId, u32 flags, u32 sourceTileX, u32 sourceTileY, s32 targetTileX, s32 targetTileY);
extern s32 Battle_ScoreAiAbilityFootprint(void *aiContext, u8 *abilityTilePairs, u32 abilityTileCount, u32 abilityId, u32 sourceTileX, u32 sourceTileY, u32 referenceUnit);
extern u8 *Battle_AllocateAiPositionCandidate(void *aiContext);
extern void MI_CpuFill8(u8 *destination, u32 fillValue, u32 byteCount);
extern s32 Rand_NextU16(void);

typedef struct { u32 actingUnit; u8 sourceTileX; u8 sourceTileY; u8 pad6[2]; u8 mapWidthTiles; u8 mapHeightTiles; u8 pad[0x1084 - 0xa]; s32 positionCandidateCount; } AiCurrentTileCandidateStatePrefixView;

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
s32 Battle_BuildAiAbilityCandidateAtCurrentTile(AiCurrentTileCandidateStatePrefixView *aiContext, u32 abilityId, u32 targetUnit)
{
    s32 footprintTileCount;
    s32 footprintTileIndex;
    u8 *abilityTilePairs;
    TileCoordinateBytePair *abilityTile;
    TileCoordinateBytePair *targetFootprintTile;
    s32 abilityTileCount;
    s32 footprintScore;
    s32 abilityTileIndex;
    TileCoordinateBytePair targetFootprintTiles[10];
    u8 *positionCandidate;
    s32 targetAnchorTileX, targetAnchorTileY;
    targetAnchorTileX = Unit_GetBattleSlotProperty(targetUnit, 0x2e);
    targetAnchorTileY = Unit_GetBattleSlotProperty(targetUnit, 0x2f);
    footprintTileCount = Unit_GetFootprintTiles((u8 *)targetFootprintTiles, targetUnit, targetAnchorTileX & 0xff, targetAnchorTileY & 0xff);
    abilityTilePairs = (u8 *)aiContext + 8 + 0x10000;
    abilityTileCount = Battle_BuildAbilityTileList(abilityTilePairs, aiContext->actingUnit, 0, abilityId, 1, aiContext->sourceTileX, aiContext->sourceTileY, (s8)aiContext->sourceTileX, (s8)aiContext->sourceTileY);
    if (abilityTileCount == 0) {
        return 0;
    }
    aiContext->positionCandidateCount = 0;
    abilityTileIndex = 0;
    goto kc;
kb:
    footprintTileIndex = 0;
    abilityTile = &((TileCoordinateBytePair *)abilityTilePairs)[abilityTileIndex];
    goto jc;
jb:
    targetFootprintTile = &targetFootprintTiles[footprintTileIndex];
    if (abilityTile->tileX == targetFootprintTile->tileX && abilityTile->tileY == targetFootprintTile->tileY) {
        footprintScore = Battle_ScoreAiAbilityFootprint(aiContext, abilityTilePairs, abilityTileCount, abilityId, aiContext->sourceTileX, aiContext->sourceTileY, aiContext->actingUnit);
        if (footprintScore != 0) {
            if (footprintScore > 0xff) footprintScore = 0xff;
            if (footprintScore < 0) footprintScore = 0;
            positionCandidate = Battle_AllocateAiPositionCandidate(aiContext);
            if (positionCandidate == 0) {
                return aiContext->positionCandidateCount;
            }
            MI_CpuFill8(positionCandidate + 4, 0, 4);
            positionCandidate[6] = footprintScore;
            positionCandidate[7] = Rand_NextU16() % 256;
            positionCandidate[2] = aiContext->sourceTileX;
            positionCandidate[3] = aiContext->sourceTileY;
            positionCandidate[0] = aiContext->sourceTileX;
            positionCandidate[1] = aiContext->sourceTileY;
            return aiContext->positionCandidateCount;
        }
    }
    footprintTileIndex++;
jc:
    if (footprintTileIndex < footprintTileCount) goto jb;
    abilityTileIndex++;
kc:
    if (abilityTileIndex < abilityTileCount) goto kb;
    return 0;
}
