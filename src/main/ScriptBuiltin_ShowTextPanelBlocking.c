#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gScriptBuiltinShowTextPanelBlockingArgumentFormat[];
extern s32 UiTextPanel_Show(s32, s32, s32, s32);
s32 ScriptBuiltin_ShowTextPanelBlocking(void *vmContext, u32 functionId)
{
    s32 panelId, messageId, verticalSlotIndex;
    ScriptVm_ReadArguments(vmContext, gScriptBuiltinShowTextPanelBlockingArgumentFormat, &panelId, &messageId, &verticalSlotIndex);
    for (;;) {
        if (panelId >= 16) {
            if (UiTextPanel_Show(1, panelId, (u16)messageId, (u8)verticalSlotIndex) != 0) break;
        } else {
            if (UiTextPanel_Show(0, panelId, (u16)messageId, (u8)verticalSlotIndex) != 0) break;
        }
        Battle_GetContext()->task->yield(1);
    }
    return 2;
}
