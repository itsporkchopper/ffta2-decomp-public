#include "types.h"
#include "script_vm.h"
#include "battle_action.h"
extern const char gScriptBuiltinSelectAiAbilityTargetPositionArgumentFormat[];
extern s32 Battle_SelectAiAbilityTargetPositionAndMarkFailure(UnitAiRuntime *, u16, s32, s32, s32, u8 *, u8 *, u8 *, u8 *);
s32 ScriptBuiltin_SelectAiAbilityTargetPosition(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    UnitAiRuntime *battleCurrentUnitAiRuntime = gBattleCurrentUnitAiRuntime[0];
    s32 abilityId, primarySortMode, secondarySortMode, targetUnitLimit;
    s32 *targetTileXOut, *targetTileYOut, *originTileXOut, *originTileYOut;
    s32 flag;
    u8 currentOriginTile[2];
    u8 fallbackDestinationTile[2];
    u8 targetTile[2];
    u8 originTile[2];
    s32 i, selectionResult;
    u8 *fallbackDestinationTileOut;
    u8 *targetTileOut;
    u8 *originTileOut;
    currentOriginTile[0] = battleCurrentUnitAiRuntime->sourceTileX;
    currentOriginTile[1] = battleCurrentUnitAiRuntime->sourceTileY;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSelectAiAbilityTargetPositionArgumentFormat, &abilityId, &primarySortMode, &secondarySortMode, &targetUnitLimit, &targetTileXOut, &targetTileYOut, &originTileXOut, &originTileYOut);
    originTileOut = 0;
    targetTileOut = originTileOut;
    fallbackDestinationTileOut = originTileOut;
    if (targetTileXOut != 0 && targetTileYOut != 0) targetTileOut = targetTile;
    if (originTileXOut != 0 && originTileYOut != 0) {
        originTileOut = originTile;
        fallbackDestinationTileOut = fallbackDestinationTile;
    }
    fallbackDestinationTile[1] = 0xff;
    fallbackDestinationTile[0] = 0xff;
    vmView->intResult = 0;
    flag = 1;
    i = 0;
    goto cond;
body:
    selectionResult = Battle_SelectAiAbilityTargetPositionAndMarkFailure(battleCurrentUnitAiRuntime, (u16)abilityId, battleCurrentUnitAiRuntime->filteredUnits[i], primarySortMode, secondarySortMode, targetTileOut, originTileOut, currentOriginTile, fallbackDestinationTileOut);
    if (selectionResult < -1) goto after;
    if (selectionResult == -1) goto next;
    vmView->intResult = selectionResult;
    if (selectionResult == 2) {
        *targetTileXOut = targetTileOut[0];
        flag = 0;
        *targetTileYOut = targetTileOut[1];
        goto after;
    }
    if (selectionResult == 1) {
        *targetTileXOut = targetTileOut[0];
        flag = 0;
        *targetTileYOut = targetTileOut[1];
        *originTileXOut = originTileOut[0];
        *originTileYOut = originTileOut[1];
        goto after;
    }
next:
    i++;
cond:
    if (i < targetUnitLimit && i < battleCurrentUnitAiRuntime->filteredUnitCount) goto body;
after:
    if (flag != 0 && fallbackDestinationTile[0] != 0xff) {
        *originTileXOut = fallbackDestinationTile[0];
        *originTileYOut = fallbackDestinationTile[1];
        vmView->intResult = 3;
    }
    return 2;
}
