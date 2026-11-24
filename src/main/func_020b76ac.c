#include "types.h"

extern u32 Unit_GetProperty(void *w, s32 k);
extern s32 Unit_GetBattleSlotProperty(void *w, s32 k);
extern s32 func_020bc680(void *w, s32 k);
extern u16 func_020b68b0(s32 n);

static inline BOOL isz(void *r)
{
    return Unit_GetProperty(r, 6) == 0;
}

s32 func_020b76ac(void *w, s32 id)
{
    s32 k;

    if (isz(w)) {
        return 0;
    }
    if (Unit_GetBattleSlotProperty(w, 0x3f) == 0) {
        return 1;
    }
    k = 10;
    goto cond;
body:
    if (id == func_020b68b0(func_020bc680(w, k))) {
        return 1;
    }
    k++;
cond:
    if (k <= 0x13) goto body;
    return 0;
}
