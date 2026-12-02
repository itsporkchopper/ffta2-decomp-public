#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gScriptBuiltinTryShowUnitMessageAndWaitArgumentFormat[];
extern s32 EventMessage_IsUnitEligibleForGroup51Message(s32, s32);
extern void EventMessage_StartScriptGroup51UnitMessageTask(s32, s32);
extern s32 EventMessage_IsUnitMessageTaskAbsent(void);
s32 ScriptBuiltin_TryShowUnitMessageAndWait(void *vmContext, u32 functionId)
{
    s32 unit;
    ScriptVm_ReadArguments(vmContext, gScriptBuiltinTryShowUnitMessageAndWaitArgumentFormat, &unit);
    if (EventMessage_IsUnitEligibleForGroup51Message(unit, 0) != 0) {
        EventMessage_StartScriptGroup51UnitMessageTask(unit, 0);
        goto c;
    b: Battle_GetContext()->task->yield(1);
    c: if (EventMessage_IsUnitMessageTaskAbsent() == 0) goto b;
    }
    return 2;
}
