#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern s32 Battle_CountUnitMatches(s32, s32, s32, s32);
s32 ScriptBuiltin_CountUnitMatchesWithFixedFilter(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    vmView->f208 = (u8)Battle_CountUnitMatches(1, 0, 0, 0);
    return 2;
}
