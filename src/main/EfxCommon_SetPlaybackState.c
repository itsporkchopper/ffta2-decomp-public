#include "types.h"
#pragma opt_strength_reduction off

typedef struct {
    s32 a;
    s32 pad;
    s32 b;
    s32 pad2;
} E;

typedef struct {
    u8 pad[0x1ed];
    u8 b1ed;
} X;

extern struct {
    E e[32];
    s32 n;
} gEfxCommonFirstHandleKey;
extern X *gEfxCommonFirstInstanceAndFollowingEntriesStorage[][4];

void EfxCommon_SetPlaybackState(s32 key, u8 val)
{
    s32 i;
    X *x;
    s32 v;

    i = 0;
    goto cond;
body:
    if (key == gEfxCommonFirstHandleKey.e[i].a) {
        x = gEfxCommonFirstInstanceAndFollowingEntriesStorage[i][0];
        v = x->b1ed;
        if (v != 0 && v != 1) {
            return;
        }
        x->b1ed = val;
        return;
    }
    i++;
cond:
    if (i < 32) goto body;
}
