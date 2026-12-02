#include "types.h"
#include "script_vm.h"
typedef struct { void *f0; } O;
extern const char gBattleScriptUnitPresentationFallbackHookArgumentFormatStorage[];
extern u32 Unit_GetProperty(u32, u32);
static inline BOOL c8(u32 id, u32 m) { return (Unit_GetProperty(id, 8) & m) != 0; }
s32 BattleScript_CallUnitPresentationFallbackHook(O *entryScriptContext, u32 sourceUnit, u32 presentationUnit, u32 abilityId)
{
    if (c8(sourceUnit, 1)) return 0;
    ScriptVm_PushArguments(entryScriptContext->f0, gBattleScriptUnitPresentationFallbackHookArgumentFormatStorage, sourceUnit, presentationUnit, abilityId);
    return ScriptVm_CallFunction(entryScriptContext->f0, 5, 1);
}
