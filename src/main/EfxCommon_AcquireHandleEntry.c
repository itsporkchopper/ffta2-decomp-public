#include "types.h"
#pragma opt_strength_reduction off

typedef struct {
    s32 a;
    s32 pad;
    s32 b;
    s32 pad2;
} E;

extern struct {
    E e[32];
    s32 n;
} gEfxCommonFirstHandleKey;
extern E gEfxCommonLastHandleEntryStorage;
extern void Efx_ReleaseInstance(s32);

E *EfxCommon_AcquireHandleEntry(u32 unused)
{
    s32 i;
    s32 j;

    i = 0;
    goto cond;
body:
    if (gEfxCommonFirstHandleKey.e[i].a == 0) {
        goto done;
    }
    i++;
cond:
    if (i < 32) goto body;
done:
    if (i != 32) {
        return &gEfxCommonFirstHandleKey.e[i];
    }
    Efx_ReleaseInstance(gEfxCommonFirstHandleKey.e[0].b);
    j = 0;
    goto cond2;
body2:
    gEfxCommonFirstHandleKey.e[j++] = gEfxCommonFirstHandleKey.e[j];
cond2:
    if (j < 31) goto body2;
    return &gEfxCommonLastHandleEntryStorage;
}
