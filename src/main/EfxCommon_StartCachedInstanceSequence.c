#include "types.h"
#pragma opt_strength_reduction off
typedef struct {
    s32 handle;
    s32 pad;
    s32 instanceAddress;
    s32 pad2;
} EfxCommonHandleEntryView;
extern struct {
    EfxCommonHandleEntryView e[32];
    s32 n;
} gEfxCommonFirstHandleKey;
extern u32 Efx_StartInstanceSequence(u32, u32);
BOOL EfxCommon_StartCachedInstanceSequence(u32 handle, u32 sequenceSelector)
{
    s32 i;
    u32 instanceAddress;
    if (sequenceSelector == 0) return 0;
    if (sequenceSelector >= 0xb) return 0;
    i = 0;
    goto cond;
body:
    if (handle == gEfxCommonFirstHandleKey.e[i].handle) {
        instanceAddress = gEfxCommonFirstHandleKey.e[i].instanceAddress;
        if (instanceAddress == 0) return 0;
        return Efx_StartInstanceSequence(instanceAddress, sequenceSelector) != 0;
    }
    i++;
cond:
    if (i < 0x20) goto body;
    return 0;
}
