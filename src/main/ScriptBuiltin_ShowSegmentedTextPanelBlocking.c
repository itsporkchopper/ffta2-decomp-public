#include "battle_context.h"
#include "event_message_task.h"
#include "script_vm.h"
extern const char gScriptBuiltinShowSegmentedTextPanelBlockingArgumentFormat[];
extern BattleContext *Battle_GetContext(void);
extern s32 EventMessage_IsSegmentedTextPanelTaskAbsent(void);
s32 ScriptBuiltin_ShowSegmentedTextPanelBlocking(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gScriptBuiltinShowSegmentedTextPanelBlockingArgumentFormat, &a);
    EventMessage_StartSegmentedTextPanelTask((u8)a);
    goto cond;
body:
    Battle_GetContext()->task->yield(1);
cond:
    if (EventMessage_IsSegmentedTextPanelTaskAbsent() == 0) goto body;
    return 2;
}
