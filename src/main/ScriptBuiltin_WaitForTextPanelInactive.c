#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gScriptBuiltinWaitForTextPanelInactiveArgumentFormat[];
extern s32 UiTextPanel_GetStateById(s32);
s32 ScriptBuiltin_WaitForTextPanelInactive(void *vmContext, u32 functionId)
{
    s32 panelId;
    ScriptVm_ReadArguments(vmContext, gScriptBuiltinWaitForTextPanelInactiveArgumentFormat, &panelId);
    goto c;
b: Battle_GetContext()->task->yield(1);
c: if (UiTextPanel_GetStateById(panelId) == 6) goto e;
    if (UiTextPanel_GetStateById(panelId) != 0) goto b;
e:  return 2;
}
