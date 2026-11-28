#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);

extern s32 Dir_ReadPositionAndTestFlag(void *, s32);
s32 ScriptBuiltin_CountUnflaggedPositionGroups(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    u32 buf;
    s32 n = 0, i;
    i = 0;
    goto c;
t:
    if (Dir_ReadPositionAndTestFlag(&buf, i) != 0) n++;
    i++;
c:
    if (i < 7) goto t;
    vmView->f208 = 7 - n;
    return 2;
}
