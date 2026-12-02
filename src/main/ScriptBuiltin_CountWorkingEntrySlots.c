#include "types.h"
#include "script_vm.h"
extern void MI_CpuFill8(void *, u32, u32);
extern u32 ClanPub_CopyWorkingEntrySlots(void *, u32);
s32 ScriptBuiltin_CountWorkingEntrySlots(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    u32 b[6];
    s32 i;
    MI_CpuFill8(b, 0, 0x18);
    ClanPub_CopyWorkingEntrySlots(b, 6);
    vmView->intResult = 0;
    i = 0;
    goto cond;
body:
    if (b[i++] != 0) vmView->intResult = vmView->intResult + 1;
cond:
    if (i < 6) goto body;
    return 2;
}
