#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char data_0211c644[];
extern void UiTextPanel_SetNormalBrightnessById(s32, s32);
s32 ScriptBuiltin_SetTextPanelNormalBrightness(S *s)
{
    s32 a, b;
    ScriptVm_ReadArguments(s, data_0211c644, &a, &b);
    UiTextPanel_SetNormalBrightnessById(a, b);
    return 2;
}
