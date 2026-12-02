#include "types.h"
#include "script_vm.h"
typedef struct { void *f0; } O;
extern const char gBattleScriptUnitOutcomeHookArgumentFormatStorage[];
extern u32 Unit_GetProperty(u32, u32);
static inline BOOL c8(u32 id, u32 m) { return (Unit_GetProperty(id, 8) & m) != 0; }
s32 BattleScript_CallUnitOutcomeHook(O *entryScriptContext, u32 unit)
{
    if (c8(unit, 1)) return 0;
    if (c8(unit, 0x20)) return 0;
    ScriptVm_PushArguments(entryScriptContext->f0, gBattleScriptUnitOutcomeHookArgumentFormatStorage, unit);
    return ScriptVm_CallFunction(entryScriptContext->f0, 3, 1);
}
