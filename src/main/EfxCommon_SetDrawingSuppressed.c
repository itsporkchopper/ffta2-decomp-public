#include "types.h"
#pragma opt_strength_reduction off

typedef struct {
    s32 handle;
    s32 pad;
    s32 b;
    s32 pad2;
} EfxCommonHandleEntryView;

typedef struct {
    u8 pad[0x228];
    u32 lo : 7;
    u32 drawingSuppressed : 1;
} X;

extern struct {
    EfxCommonHandleEntryView e[32];
    s32 n;
} gEfxCommonFirstHandleKey;
extern X *gEfxCommonFirstInstanceAndFollowingEntriesStorage[][4];

void EfxCommon_SetDrawingSuppressed(s32 handle, s32 suppress)
{
    s32 i;
    X *instance;

    i = 0;
    goto cond;
body:
    if (handle == gEfxCommonFirstHandleKey.e[i].handle) {
        instance = gEfxCommonFirstInstanceAndFollowingEntriesStorage[i][0];
        if (suppress == 0) {
            instance->drawingSuppressed = 0;
        } else {
            instance->drawingSuppressed = 1;
        }
        return;
    }
    i++;
cond:
    if (i < 32) goto body;
}
