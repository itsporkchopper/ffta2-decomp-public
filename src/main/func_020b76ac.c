#include "types.h"

extern u32 func_020b4e18(void *w, s32 k);
extern s32 func_020b5424(void *w, s32 k);
extern s32 func_020bc680(void *w, s32 k);
extern u16 func_020b68b0(s32 n);

static inline BOOL isz(void *r)
{
    return func_020b4e18(r, 6) == 0;
}

s32 func_020b76ac(void *w, s32 id)
{
    s32 k;

    if (isz(w)) {
        return 0;
    }
    if (func_020b5424(w, 0x3f) == 0) {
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
