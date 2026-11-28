#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinSetPrimaryTextArgumentOpcode15FArgumentFormat[];
extern void Text_SetPrimaryArgument(s32);
s32 ScriptBuiltin_SetPrimaryTextArgumentOpcode15F(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSetPrimaryTextArgumentOpcode15FArgumentFormat, &a);
    Text_SetPrimaryArgument(a);
    return 2;
}
