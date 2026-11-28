#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinHideTextPanelArgumentFormat[];
extern void UiTextPanel_HideById(s32);
s32 ScriptBuiltin_HideTextPanel(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinHideTextPanelArgumentFormat, &a);
    UiTextPanel_HideById(a);
    return 2;
}
