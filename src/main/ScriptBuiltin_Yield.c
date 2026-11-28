#include "types.h"
typedef struct { u8 pad[0xc]; void (*f0c)(s32 a); } V;
extern const char gScriptBuiltinYieldArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
s32 ScriptBuiltin_Yield(void *self, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(self, gScriptBuiltinYieldArgumentFormat, &a);
    ((V *)*(u32 *)(Battle_GetContext() + 0xc000 + 0x90c))->f0c(a);
    return 2;
}
