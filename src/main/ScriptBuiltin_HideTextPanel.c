#include "types.h"
#include "script_vm.h"
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinHideTextPanelArgumentFormat[];
extern void UiTextPanel_HideById(s32);
s32 ScriptBuiltin_HideTextPanel(void *vmContext, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vmContext, gScriptBuiltinHideTextPanelArgumentFormat, &a);
    UiTextPanel_HideById(a);
    return 2;
}
