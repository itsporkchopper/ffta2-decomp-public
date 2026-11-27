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
extern s32 gEfxCommonFirstInstanceAndFollowingEntriesStorage[][4];

void EfxCommon_UnregisterInstance(s32 key)
{
    s32 i;
    s32 *q;

    i = 0;
    goto cond;
body:
    if (gEfxCommonFirstHandleKey.e[i].a == 0) {
        return;
    }
    q = gEfxCommonFirstInstanceAndFollowingEntriesStorage[i];
    if (*q == key) {
        goto cond2;
    body2:
        gEfxCommonFirstHandleKey.e[i++] = gEfxCommonFirstHandleKey.e[i];
    cond2:
        if (i < 31) goto body2;
        gEfxCommonFirstHandleKey.e[31].a = 0;
        return;
    }
    i++;
cond:
    if (i < 32) goto body;
}
