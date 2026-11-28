#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinSetTextPanelNormalBrightnessArgumentFormat[];
extern void UiTextPanel_SetNormalBrightnessById(s32, s32);
s32 ScriptBuiltin_SetTextPanelNormalBrightness(void *vmContext, u32 functionId)
{
    S *s = vmContext;
    s32 a, b;
    ScriptVm_ReadArguments(s, gScriptBuiltinSetTextPanelNormalBrightnessArgumentFormat, &a, &b);
    UiTextPanel_SetNormalBrightnessById(a, b);
    return 2;
}
