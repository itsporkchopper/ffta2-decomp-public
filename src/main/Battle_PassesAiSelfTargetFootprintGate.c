#include "types.h"
#include "unit_actor.h"
typedef struct { u8 pad[0x10]; u8 widthTiles; u8 heightTiles; } TileSearchRequestPrefixView;
#include "battle_action.h"
extern u32 UnitActor_GetUnit(UnitActor *unitActor);
extern u32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern s32 Array_ContainsBytePair(u32 tilePairs, u32 n, u32 tileX, u32 tileY);
extern s32 Battle_IsActorTileAllowedBySearchAndObjects(UnitActor *unitActor, u32 tileX, u32 tileY, u16 searchNodeValueLimit);
s32 Battle_PassesAiSelfTargetFootprintGate(UnitAiRuntime *aiContext, UnitActor *unitActor, u32 affectedTilePairs, u32 affectedTileCount)
{
    u32 searchNodeValueLimit = Unit_GetBattleSlotProperty(UnitActor_GetUnit(unitActor), 0x34);
    u8 j;
    u8 i;
    if (unitActor->tileSearchRequest == 0) {
        return Array_ContainsBytePair(affectedTilePairs, affectedTileCount, aiContext->sourceTileX, aiContext->sourceTileY) != 0 ? 1 : 0;
    }
    i = 0;
    goto oc;
ob:
    j = 0;
    goto ic;
ib:
    if (Array_ContainsBytePair(affectedTilePairs, affectedTileCount, j, i) == 0) {
        if (Battle_IsActorTileAllowedBySearchAndObjects(unitActor, j, i, searchNodeValueLimit) != 0) return 1;
    }
    j++;
ic:
    if (j < ((TileSearchRequestPrefixView *)unitActor->tileSearchRequest)->widthTiles) goto ib;
    i++;
oc:
    if (i < ((TileSearchRequestPrefixView *)unitActor->tileSearchRequest)->heightTiles) goto ob;
    return 0;
}
