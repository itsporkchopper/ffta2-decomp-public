#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern void UiWindow_HideNumberPair(void);
s32 ScriptBuiltin_HideNumberPair(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    UiWindow_HideNumberPair();
    return 2;
}
