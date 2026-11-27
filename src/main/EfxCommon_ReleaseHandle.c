#include "types.h"
#pragma opt_strength_reduction off

typedef struct {
    s32 handle;
    s32 pad;
    s32 instance;
    s32 pad2;
} E;

extern struct {
    E entries[32];
    s32 n;
} gEfxCommonFirstHandleKey;
extern void Efx_ReleaseInstance(s32);

void EfxCommon_ReleaseHandle(s32 handle)
{
    s32 i;
    E *entry;

    i = 0;
    goto cond;
body:
    entry = &gEfxCommonFirstHandleKey.entries[i];
    if (entry->handle == 0) {
        return;
    }
    if (entry->handle == handle) {
        Efx_ReleaseInstance(entry->instance);
        goto cond2;
    body2:
        gEfxCommonFirstHandleKey.entries[i++] = gEfxCommonFirstHandleKey.entries[i];
    cond2:
        if (i < 31) goto body2;
        gEfxCommonFirstHandleKey.entries[31].handle = 0;
        return;
    }
    i++;
cond:
    if (i < 32) goto body;
}
