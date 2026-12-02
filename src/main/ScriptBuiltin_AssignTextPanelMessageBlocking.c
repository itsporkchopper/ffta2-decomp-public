#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gScriptBuiltinAssignTextPanelMessageBlockingArgumentFormat[];
extern s32 UiTextPanel_AssignMessageById(s32, s32, s32);
s32 ScriptBuiltin_AssignTextPanelMessageBlocking(void *vmContext, u32 functionId)
{
    s32 a, b;
    ScriptVm_ReadArguments(vmContext, gScriptBuiltinAssignTextPanelMessageBlockingArgumentFormat, &a, &b);
    for (;;) {
        if (a >= 16) {
            if (UiTextPanel_AssignMessageById(1, a, (u16)b) != 0) break;
        } else {
            if (UiTextPanel_AssignMessageById(0, a, (u16)b) != 0) break;
        }
        Battle_GetContext()->task->yield(1);
    }
    return 2;
}
