#include "battle_action.h"
#include "script_vm.h"
extern const char gScriptBuiltinSelectPairedAiAbilitiesAndPositionsArgumentFormat[];
extern s32 Battle_SelectPairedAiAbilitiesAndPositions(UnitAiRuntime *, s32, s32, s32, u16 *, u16 *, u8 *, u8 *, u8 *, s32);
s32 ScriptBuiltin_SelectPairedAiAbilitiesAndPositions(void *vmContext, u32 functionId)
{
    ScriptVm *scriptContext = vmContext;
    s32 primarySortMode, secondarySortMode, secondCandidateLimit, scoreModeAndFlags;
    s32 *firstAbilityIdOut, *firstTargetTileXOut, *firstTargetTileYOut, *firstOriginOrFallbackTileXOut, *firstOriginOrFallbackTileYOut, *secondAbilityIdOut, *secondTargetTileXOut, *secondTargetTileYOut;
    u16 firstAbilityId;
    u16 secondAbilityId;
    u8 firstTargetTile[2];
    u8 firstOriginOrFallbackTile[2];
    u8 secondTargetTile[2];
    u8 *firstTargetTileOut, *firstOriginOrFallbackTileOut, *secondTargetTileOut;
    ScriptVm_ReadArguments(scriptContext, gScriptBuiltinSelectPairedAiAbilitiesAndPositionsArgumentFormat, &scoreModeAndFlags, &primarySortMode, &secondarySortMode, &firstAbilityIdOut, &firstTargetTileXOut, &firstTargetTileYOut, &firstOriginOrFallbackTileXOut, &firstOriginOrFallbackTileYOut, &secondAbilityIdOut, &secondTargetTileXOut, &secondTargetTileYOut, &secondCandidateLimit);
    firstTargetTileOut = firstTargetTileXOut == 0 ? 0 : firstTargetTile;
    firstOriginOrFallbackTileOut = firstOriginOrFallbackTileXOut == 0 ? 0 : firstOriginOrFallbackTile;
    secondTargetTileOut = secondTargetTileXOut == 0 ? 0 : secondTargetTile;
    gBattleCurrentUnitAiRuntime[0]->pairedAbilitySelection = 1;
    scriptContext->intResult = Battle_SelectPairedAiAbilitiesAndPositions(gBattleCurrentUnitAiRuntime[0], scoreModeAndFlags, primarySortMode, secondarySortMode, &firstAbilityId, &secondAbilityId, firstTargetTileOut, firstOriginOrFallbackTileOut, secondTargetTileOut, secondCandidateLimit);
    *firstAbilityIdOut = firstAbilityId;
    *secondAbilityIdOut = secondAbilityId;
    if (firstTargetTileOut != 0) {
        *firstTargetTileXOut = firstTargetTileOut[0];
        *firstTargetTileYOut = firstTargetTileOut[1];
    }
    if (firstOriginOrFallbackTileOut != 0) {
        *firstOriginOrFallbackTileXOut = firstOriginOrFallbackTileOut[0];
        *firstOriginOrFallbackTileYOut = firstOriginOrFallbackTileOut[1];
    }
    if (secondTargetTileOut != 0) {
        *secondTargetTileXOut = secondTargetTileOut[0];
        *secondTargetTileYOut = secondTargetTileOut[1];
    }
    return 2;
}
