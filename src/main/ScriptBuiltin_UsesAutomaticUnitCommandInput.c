#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gScriptBuiltinUsesAutomaticUnitCommandInputArgumentFormat[];
extern s32 Battle_UsesAutomaticUnitCommandInput(s32);
s32 ScriptBuiltin_UsesAutomaticUnitCommandInput(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 unit;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinUsesAutomaticUnitCommandInputArgumentFormat, &unit);
    vmView->intResult = Battle_UsesAutomaticUnitCommandInput(unit);
    return 2;
}
