#include "types.h"
#include "script_vm.h"
typedef struct { void *scriptVm; } O;
extern const char gBattleScriptUnitFunctionArgumentsFormat[];
extern u32 Unit_GetProperty(u32, u32);
static inline BOOL c6(u32 id) { return Unit_GetProperty(id, 6) == 0; }
static inline BOOL c8(u32 id, u32 m) { return (Unit_GetProperty(id, 8) & m) != 0; }
s32 BattleScript_CallFunctionWithUnitArguments(O *scriptContext, u32 unit, u32 b)
{
    if (c6(unit)) return 0;
    if (c8(unit, 0x20)) return 0;
    ScriptVm_PushArguments(scriptContext->scriptVm, gBattleScriptUnitFunctionArgumentsFormat, unit, b);
    return ScriptVm_CallFunction(scriptContext->scriptVm, 1, 1);
}
