#include "types.h"
#pragma opt_propagation off
typedef struct { u8 p0[4]; u8 b4, b5; u8 p1[2]; u8 b8, b9; } S;
extern s32 Battle_HasUnitPlacementCapacity(s32 placementCapacity);
extern s32 EventScript_ResolvePlacementTemplateIndex(s32 templateSelector);
extern s32 Battle_BuildAbilityTileList(u8 *tilePairsOut, u32 actingUnit, u32 weaponId, s32 abilityId, s32 flags, s32 sourceTileX, s32 sourceTileY, s32 targetTileX, s32 targetTileY);
extern u32 Unit_FindAtTile(u32 tileX, u32 tileY);
extern s32 Rand_NextU16(void);
extern void Array_SortGridIndicesByMode(u8 *aiContext, s32 sortMode, u32 initializeFullGrid);
extern void Array_GetSortedGridCoordinates(u8 *aiContext, s32 sortedTileIndex, u8 *tileXOut, u8 *tileYOut);
s32 Battle_FindUnoccupiedAiAbilityTile(u8 *aiContext, s32 abilityId, s32 sortMode, u8 *tileCoordinatesOut)
{
    u32 sourceTileX, sourceTileY;
    u16 *tileCountPointer;
    u8 *abilityTileCursor;
    s32 abilityTileCount;
    s32 abilityTileIndex;
    u8 *tileIndexList;
    if (Battle_HasUnitPlacementCapacity(-1) == 0) return 0;
    if (EventScript_ResolvePlacementTemplateIndex(0x7f) == 0xff) return 0;
    sourceTileY = aiContext[5];
    sourceTileX = aiContext[4];
    abilityTileCursor = aiContext + 8 + 0x10000;
    abilityTileCount = Battle_BuildAbilityTileList(abilityTileCursor, *(u32 *)aiContext, 0, abilityId, 0, sourceTileX, sourceTileY, (s8)sourceTileX, (s8)sourceTileY);
    if (abilityTileCount == 0) return 0;
    tileIndexList = aiContext + 0x80 + *(s32 *)(aiContext + 0x74) * 0x802;
    tileCountPointer = (u16 *)(tileIndexList + 0x800);
    *tileCountPointer = 0;
    abilityTileIndex = 0;
    goto cd;
bd:
    if (Unit_FindAtTile(abilityTileCursor[0], abilityTileCursor[1]) == 0) {
        u16 *tileIndices = (u16 *)tileIndexList;
        tileIndices[tileIndices[0x400]++] = aiContext[8] * abilityTileCursor[1] + abilityTileCursor[0];
    }
    abilityTileIndex++;
    abilityTileCursor += 2;
cd:
    if (abilityTileIndex < abilityTileCount) goto bd;
    {
        u32 unoccupiedTileCount = *(u16 *)(tileIndexList + 0x800);
        s32 selectionSpan;
        s32 selectedTileIndex;
        if (unoccupiedTileCount == 0) return 0;
        selectionSpan = unoccupiedTileCount >> 2;
        selectedTileIndex = Rand_NextU16() % selectionSpan;
        Array_SortGridIndicesByMode(aiContext, sortMode, 0);
        Array_GetSortedGridCoordinates(aiContext, selectedTileIndex, tileCoordinatesOut, tileCoordinatesOut + 1);
    }
    return 2;
}
