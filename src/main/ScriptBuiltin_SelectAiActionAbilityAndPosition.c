#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinSelectAiActionAbilityAndPositionArgumentFormat[];
#include "battle_action.h"
extern s32 Battle_SelectAiActionAbilityAndPosition(UnitAiRuntime *, s32, s32, s32, u16 *, u8 *, u8 *);
s32 ScriptBuiltin_SelectAiActionAbilityAndPosition(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 primarySortMode, secondarySortMode, candidateLimit;
    s32 *abilityIdOut, *targetTileXOut, *targetTileYOut, *originOrFallbackTileXOut, *originOrFallbackTileYOut;
    u8 *targetTileOut, *originOrFallbackTileOut;
    u16 abilityId;
    u8 targetTile[2];
    u8 originOrFallbackTile[2];
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSelectAiActionAbilityAndPositionArgumentFormat, &primarySortMode, &secondarySortMode, &candidateLimit, &abilityIdOut, &targetTileXOut, &targetTileYOut, &originOrFallbackTileXOut, &originOrFallbackTileYOut);
    targetTileOut = 0;
    originOrFallbackTileOut = targetTileOut;
    if (targetTileXOut != 0 && targetTileYOut != 0) targetTileOut = targetTile;
    if (originOrFallbackTileXOut != 0 && originOrFallbackTileYOut != 0) originOrFallbackTileOut = originOrFallbackTile;
    vmView->intResult = Battle_SelectAiActionAbilityAndPosition(gBattleCurrentUnitAiRuntime[0], primarySortMode, secondarySortMode, candidateLimit, &abilityId, targetTileOut, originOrFallbackTileOut);
    if (targetTileOut != 0) {
        *targetTileXOut = targetTileOut[0];
        *targetTileYOut = targetTileOut[1];
    }
    if (originOrFallbackTileOut != 0) {
        *originOrFallbackTileXOut = originOrFallbackTileOut[0];
        *originOrFallbackTileYOut = originOrFallbackTileOut[1];
    }
    if (abilityIdOut != 0) *abilityIdOut = abilityId;
    return 2;
}
