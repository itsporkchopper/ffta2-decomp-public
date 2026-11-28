#include "script_vm_native.h"
#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern u32 Rand_NextU32(u32);
s32 ScriptBuiltin_GetRandomU16(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    u32 n = Rand_NextU32(0) % 20 + 1;
    u32 i = 0;
    u32 z = 0;
    goto cond;
body:
    vmView->f208 = (u16)Rand_NextU32(z);
    i++;
cond:
    if (i < n) goto body;
    return 2;
}
