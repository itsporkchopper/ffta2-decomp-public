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

E *EfxCommon_FindHandleEntry(s32 key)
{
    s32 i;
    s32 v;

    i = 0;
    goto cond;
body:
    v = gEfxCommonFirstHandleKey.e[i].a;
    if (key == v) {
        return &gEfxCommonFirstHandleKey.e[i];
    }
    if (v == 0) {
        goto end;
    }
    i++;
cond:
    if (i < 32) goto body;
end:
    return 0;
}
