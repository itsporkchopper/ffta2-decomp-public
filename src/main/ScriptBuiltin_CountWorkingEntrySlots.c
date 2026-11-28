#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void MI_CpuFill8(void *, u32, u32);
extern u32 ClanPub_CopyWorkingEntrySlots(void *, u32);
s32 ScriptBuiltin_CountWorkingEntrySlots(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    u32 b[6];
    s32 i;
    MI_CpuFill8(b, 0, 0x18);
    ClanPub_CopyWorkingEntrySlots(b, 6);
    vmView->f208 = 0;
    i = 0;
    goto cond;
body:
    if (b[i++] != 0) vmView->f208 = vmView->f208 + 1;
cond:
    if (i < 6) goto body;
    return 2;
}
