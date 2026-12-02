#include "types.h"
#include "script_vm.h"
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinRequestStatusIconVisibilityArgumentFormat[];
extern void UnitActor_RequestStatusIconFadeIn(void);
extern void UnitActor_RequestStatusIconSelectionRebuild(void);
extern void UnitActor_RequestStatusIconFadeOut(void);
s32 ScriptBuiltin_RequestStatusIconVisibility(void *vmContext, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vmContext, gScriptBuiltinRequestStatusIconVisibilityArgumentFormat, &a);
    if (a != 0) {
        UnitActor_RequestStatusIconFadeIn();
        UnitActor_RequestStatusIconSelectionRebuild();
    } else {
        UnitActor_RequestStatusIconFadeOut();
    }
    return 2;
}
