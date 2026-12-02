#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gScriptBuiltinRunDismissibleMessagePromptArgumentFormat[];
extern s32 Obj_RunDismissibleMessagePrompt(s32, s32, s32);
s32 ScriptBuiltin_RunDismissibleMessagePrompt(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 messageId, menuCueSelector;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinRunDismissibleMessagePromptArgumentFormat, &messageId, &menuCueSelector);
    vmView->intResult = Obj_RunDismissibleMessagePrompt(messageId, menuCueSelector, (s32)Battle_GetContext()->task);
    return 2;
}
