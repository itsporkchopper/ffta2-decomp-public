#include "types.h"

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
extern u32 gEfxCommonFirstInstanceAndFollowingEntriesStorage[][4];

extern void Mem_SetAllocMode(u32);
extern void Mem_ResetAllocMode(void);
extern u32 Efx_StartInstanceSequence(u32, s32);

u32 EfxCommon_StartSequence(s32 key, s32 n)
{
    s32 i;
    u32 x;
    u32 r;

    if (n <= 0) {
        return 0;
    }
    if (n >= 11) {
        return 0;
    }
    i = 0;
    goto cond;
body:
    if (key == gEfxCommonFirstHandleKey.e[i].a) {
        x = gEfxCommonFirstInstanceAndFollowingEntriesStorage[i][0];
        if (x == 0) {
            return 0;
        }
        Mem_SetAllocMode(6);
        r = Efx_StartInstanceSequence(x, n);
        Mem_ResetAllocMode();
        return r;
    }
    i++;
cond:
    if (i < 32) goto body;
    return 0;
}
