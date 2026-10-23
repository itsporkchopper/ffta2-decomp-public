#include "types.h"

extern u32 func_020b4e18(void *u, u32 n);
extern u8 *func_020bcaa4(void);
extern void *func_020bae00(u32 a, void *u);

static inline BOOL z6(void *u)
{
    return func_020b4e18(u, 6) == 0;
}

void *func_020ba970(void *u)
{
    u8 *p;
    s32 i;

    if (u == 0) return 0;
    p = func_020bcaa4();
    i = 0;
    goto cond;
body:
    if (!z6(p)) {
        if (u == (void *)func_020b4e18(p, 4)) return p;
    }
    i++;
    p += 0x11c;
cond:
    if (i < 0xc) goto body;
    return func_020bae00(4, u);
}
