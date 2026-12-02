#include "types.h"
#include "script_vm.h"

extern const char gScriptBuiltinSelectAiActionForTargetUnitArgumentFormat[];
#include "battle_action.h"
extern s32 Battle_SelectAiActionForTargetUnit(UnitAiRuntime *, s32, s32, s32, u8 *, u8 *, s32, s32);
s32 ScriptBuiltin_SelectAiActionForTargetUnit(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 targetUnit, secondarySortMode;
    s32 *targetTileXOut, *targetTileYOut, *originTileXOut, *originTileYOut;
    s32 C, H, I;
    u8 targetTile[2];
    u8 originTile[2];
    u8 *targetTileOut, *originTileOut;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSelectAiActionForTargetUnitArgumentFormat, &targetUnit, &secondarySortMode, &C, &targetTileXOut, &targetTileYOut, &originTileXOut, &originTileYOut, &H, &I);
    originTileOut = 0;
    targetTileOut = originTileOut;
    if (targetTileXOut != 0 && targetTileYOut != 0) targetTileOut = targetTile;
    if (originTileXOut != 0 && originTileYOut != 0) originTileOut = originTile;
    vmView->intResult = Battle_SelectAiActionForTargetUnit(gBattleCurrentUnitAiRuntime[0], targetUnit, secondarySortMode, C, targetTileOut, originTileOut, H, I);
    if (targetTileOut != 0) {
        *targetTileXOut = targetTileOut[0];
        *targetTileYOut = targetTileOut[1];
    }
#ifdef BUGFIX
    if (originTileOut != 0) {
#else
    //! @bug Guards the origin copy with targetTileOut, so null origin outputs are written through and given ones are skipped when the target outputs are null.
    if (targetTileOut != 0) {
#endif
        *originTileXOut = originTileOut[0];
        *originTileYOut = originTileOut[1];
    }
    return 2;
}
