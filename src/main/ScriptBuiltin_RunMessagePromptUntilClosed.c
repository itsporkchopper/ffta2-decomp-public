#include "battle_context.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } TaskYieldPrefixView;
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gScriptBuiltinRunMessagePromptUntilClosedArgumentFormat[];
extern s32 Obj_RunMessagePromptUntilClosed(s32, s32, s32, TaskYieldPrefixView *);
s32 ScriptBuiltin_RunMessagePromptUntilClosed(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 messageId, menuCueSelector, c, d;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinRunMessagePromptUntilClosedArgumentFormat, &messageId, &menuCueSelector, &c);
    vmView->intResult = Obj_RunMessagePromptUntilClosed(messageId, menuCueSelector, c, (*(TaskYieldPrefixView * *)&Battle_GetContext()->task));
    return 2;
}
