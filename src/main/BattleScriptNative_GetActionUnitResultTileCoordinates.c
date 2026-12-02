#include "battle_action.h"
#include "script_vm.h"
extern const char gBattleScriptNativeGetActionUnitResultTileCoordinatesArgumentFormatStorage[];
extern BattleUnitResult *Battle_GetActionUnitEntryByIndex(s32, s32);
s32 BattleScriptNative_GetActionUnitResultTileCoordinates(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    u8 *clientContext = (u8 *)vmView->clientContext;
    s32 entryIndex;
    s32 *resultTileXOut, *resultTileYOut;
    BattleUnitResult *unitResult;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeGetActionUnitResultTileCoordinatesArgumentFormatStorage, &entryIndex, &resultTileXOut, &resultTileYOut);
    unitResult = Battle_GetActionUnitEntryByIndex(*(s32 *)(clientContext + 8), entryIndex);
    *resultTileXOut = unitResult->steps[4].resultTileX;
    *resultTileYOut = unitResult->steps[4].resultTileY;
    return 2;
}
