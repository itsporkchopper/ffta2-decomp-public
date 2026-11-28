#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinRequestStatusIconVisibilityArgumentFormat[];
extern void UnitActor_RequestStatusIconFadeIn(void);
extern void UnitActor_RequestStatusIconSelectionRebuild(void);
extern void UnitActor_RequestStatusIconFadeOut(void);
s32 ScriptBuiltin_RequestStatusIconVisibility(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinRequestStatusIconVisibilityArgumentFormat, &a);
    if (a != 0) {
        UnitActor_RequestStatusIconFadeIn();
        UnitActor_RequestStatusIconSelectionRebuild();
    } else {
        UnitActor_RequestStatusIconFadeOut();
    }
    return 2;
}
