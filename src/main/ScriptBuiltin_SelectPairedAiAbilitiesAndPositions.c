#include "types.h"
typedef struct { u8 pad[0x208]; s32 selectionResult; } ScriptPairedAiResultContextPrefixView;
typedef struct { u16 pad0[5]; u16 pad : 4; u16 f4 : 1; } X;
extern const char gScriptBuiltinSelectPairedAiAbilitiesAndPositionsArgumentFormat[];
extern ScriptPairedAiResultContextPrefixView *gBattleCurrentUnitAiRuntime;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_SelectPairedAiAbilitiesAndPositions(void *, s32, s32, s32, u16 *, u16 *, u8 *, u8 *, u8 *, s32);
s32 ScriptBuiltin_SelectPairedAiAbilitiesAndPositions(void *vmContext, u32 functionId)
{
    ScriptPairedAiResultContextPrefixView *scriptContext = vmContext;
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
    ((X *)gBattleCurrentUnitAiRuntime)->f4 = 1;
    scriptContext->selectionResult = Battle_SelectPairedAiAbilitiesAndPositions(gBattleCurrentUnitAiRuntime, scoreModeAndFlags, primarySortMode, secondarySortMode, &firstAbilityId, &secondAbilityId, firstTargetTileOut, firstOriginOrFallbackTileOut, secondTargetTileOut, secondCandidateLimit);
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
