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
extern u32 Efx_StartInstanceSequence(u32, u32);
BOOL EfxCommon_StartCachedInstanceSequence(u32 a, u32 b)
{
    s32 i;
    u32 h;
    if (b == 0) return 0;
    if (b >= 0xb) return 0;
    i = 0;
    goto cond;
body:
    if (a == gEfxCommonFirstHandleKey.e[i].a) {
        h = gEfxCommonFirstHandleKey.e[i].b;
        if (h == 0) return 0;
        return Efx_StartInstanceSequence(h, b) != 0;
    }
    i++;
cond:
    if (i < 0x20) goto body;
    return 0;
}
