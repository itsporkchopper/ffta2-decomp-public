#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinRunDismissibleMessagePromptArgumentFormat[];
extern s32 Obj_RunDismissibleMessagePrompt(s32, s32, s32);
s32 ScriptBuiltin_RunDismissibleMessagePrompt(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a, b;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinRunDismissibleMessagePromptArgumentFormat, &a, &b);
    vmView->f208 = Obj_RunDismissibleMessagePrompt(a, b, *(s32 *)(Battle_GetContext() + 0xc90c));
    return 2;
}
