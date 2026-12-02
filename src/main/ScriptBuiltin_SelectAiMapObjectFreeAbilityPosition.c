#include "types.h"
#include "script_vm.h"

extern const char gScriptBuiltinSelectAiMapObjectFreeAbilityPositionArgumentFormat[];
#include "battle_action.h"
extern s32 Battle_SelectAiMapObjectFreeAbilityPosition(UnitAiRuntime *, u16 *, s32, s32, u8 *, u8 *, s32);
s32 ScriptBuiltin_SelectAiMapObjectFreeAbilityPosition(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 *abilityIdOut;
    s32 placementTileSortMode, sourceTileSortMode;
    s32 *placementTileXOut, *placementTileYOut, *sourceTileXOut, *sourceTileYOut;
    s32 minimumPlacementScanCount;
    u16 selectedAbilityId;
    u8 placementTile[2];
    u8 sourceTile[2];
    u8 *placementTileOut, *sourceTileOut;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSelectAiMapObjectFreeAbilityPositionArgumentFormat, &abilityIdOut, &placementTileSortMode, &sourceTileSortMode, &placementTileXOut, &placementTileYOut, &sourceTileXOut, &sourceTileYOut, &minimumPlacementScanCount);
    sourceTileOut = 0;
    placementTileOut = sourceTileOut;
    if (placementTileXOut != 0 && placementTileYOut != 0) placementTileOut = placementTile;
    if (sourceTileXOut != 0 && sourceTileYOut != 0) sourceTileOut = sourceTile;
    selectedAbilityId = 0;
    vmView->intResult = Battle_SelectAiMapObjectFreeAbilityPosition(gBattleCurrentUnitAiRuntime[0], &selectedAbilityId, placementTileSortMode, sourceTileSortMode, placementTileOut, sourceTileOut, minimumPlacementScanCount);
    *abilityIdOut = selectedAbilityId;
    if (placementTileOut != 0) {
        *placementTileXOut = placementTileOut[0];
        *placementTileYOut = placementTileOut[1];
    }
    if (sourceTileOut != 0) {
        *sourceTileXOut = sourceTileOut[0];
        *sourceTileYOut = sourceTileOut[1];
    }
    return 2;
}
