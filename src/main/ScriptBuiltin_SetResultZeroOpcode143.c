#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern s32 ScriptBuiltin_ReturnZeroForOpcode143(void);
s32 ScriptBuiltin_SetResultZeroOpcode143(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    vmView->f208 = ScriptBuiltin_ReturnZeroForOpcode143();
    return 2;
}
