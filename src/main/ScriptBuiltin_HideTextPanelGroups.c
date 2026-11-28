#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern void UiTextPanel_HideGroup(s32);
s32 ScriptBuiltin_HideTextPanelGroups(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    UiTextPanel_HideGroup(0);
    UiTextPanel_HideGroup(1);
    return 2;
}
