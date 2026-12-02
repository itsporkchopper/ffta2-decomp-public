#include "types.h"
#include "script_vm.h"
typedef struct { void *f0; } O;
extern const char gBattleScriptEntryFunctionArgumentsFormat[];
s32 BattleScript_CallEntryFunctionWithArguments(O *entryScriptContext, u32 sourceUnit, u32 targetUnit, u32 abilityId, u32 effectValue, u32 outcomeFlags, u16 reactionAbilityId, u32 operationFunctionIndex)
{
    ScriptVm_PushArguments(entryScriptContext->f0, gBattleScriptEntryFunctionArgumentsFormat, sourceUnit, targetUnit, abilityId, effectValue, outcomeFlags, reactionAbilityId, operationFunctionIndex);
    return ScriptVm_CallFunction(entryScriptContext->f0, 0, 1);
}
