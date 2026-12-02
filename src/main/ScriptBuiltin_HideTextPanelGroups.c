#include "types.h"
#include "script_vm.h"
extern s32 Battle_GetContext(void);
extern void UiTextPanel_HideGroup(s32);
s32 ScriptBuiltin_HideTextPanelGroups(void *vmContext, u32 functionId)
{
    UiTextPanel_HideGroup(0);
    UiTextPanel_HideGroup(1);
    return 2;
}
