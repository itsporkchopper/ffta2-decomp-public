#include "types.h"
#pragma opt_strength_reduction off

typedef struct {
    s32 a;
    s32 pad;
    s32 b;
    s32 pad2;
} E;

typedef struct {
    u8 pad[0x228];
    u32 lo : 7;
    u32 flag : 1;
} X;

extern struct {
    E e[32];
    s32 n;
} gEfxCommonFirstHandleKey;
extern X *gEfxCommonFirstInstanceAndFollowingEntriesStorage[][4];

void EfxCommon_SetDrawingSuppressed(s32 key, s32 on)
{
    s32 i;
    X *x;

    i = 0;
    goto cond;
body:
    if (key == gEfxCommonFirstHandleKey.e[i].a) {
        x = gEfxCommonFirstInstanceAndFollowingEntriesStorage[i][0];
        if (on == 0) {
            x->flag = 0;
        } else {
            x->flag = 1;
        }
        return;
    }
    i++;
cond:
    if (i < 32) goto body;
}
