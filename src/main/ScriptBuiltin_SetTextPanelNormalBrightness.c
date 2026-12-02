#include "types.h"
#include "script_vm.h"
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinSetTextPanelNormalBrightnessArgumentFormat[];
extern void UiTextPanel_SetNormalBrightnessById(s32, s32);
s32 ScriptBuiltin_SetTextPanelNormalBrightness(void *vmContext, u32 functionId)
{
    s32 a, b;
    ScriptVm_ReadArguments(vmContext, gScriptBuiltinSetTextPanelNormalBrightnessArgumentFormat, &a, &b);
    UiTextPanel_SetNormalBrightnessById(a, b);
    return 2;
}
