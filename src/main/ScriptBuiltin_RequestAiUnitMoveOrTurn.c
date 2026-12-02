#include "script_vm.h"
extern u8 gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat[];
#include "battle_action.h"
extern u32 Battle_RequestAiUnitMoveOrTurn(UnitAiRuntime *aiContext, u32 x, u32 y);
s32 ScriptBuiltin_RequestAiUnitMoveOrTurn(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    u32 x, y;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinRequestAiUnitMoveOrTurnArgumentFormat, &x, &y);
    vmView->intResult = Battle_RequestAiUnitMoveOrTurn(gBattleCurrentUnitAiRuntime[0], (u8)x, (u8)y);
    return 2;
}
