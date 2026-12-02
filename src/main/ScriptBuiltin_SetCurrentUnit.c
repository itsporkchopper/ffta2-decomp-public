#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gScriptBuiltinSetCurrentUnitArgumentFormatStorage[];
s32 ScriptBuiltin_SetCurrentUnit(void *vmContext, u32 functionId)
{
    ScriptVm_ReadArguments(vmContext, gScriptBuiltinSetCurrentUnitArgumentFormatStorage, (s32)&Battle_GetContext()->currentUnit);
    return 2;
}
