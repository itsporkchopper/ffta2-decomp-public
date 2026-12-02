#include "types.h"
#include "script_vm.h"

extern s32 Dir_ReadPositionAndTestFlag(void *, s32);
s32 ScriptBuiltin_CountUnflaggedPositionGroups(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    u32 buf;
    s32 n = 0, i;
    i = 0;
    goto c;
t:
    if (Dir_ReadPositionAndTestFlag(&buf, i) != 0) n++;
    i++;
c:
    if (i < 7) goto t;
    vmView->intResult = 7 - n;
    return 2;
}
