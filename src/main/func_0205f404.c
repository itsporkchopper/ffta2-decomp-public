#include "types.h"

extern u16 *func_020b4e18(void *a, s32 b);
extern s32 func_02048b08(s32 a);

s32 func_0205f404(void *a)
{
    u16 *p = func_020b4e18(a, 0x25);
    s32 i;
    i = 0;
    goto cond;
body:
    if (p[i] != 0) {
        if (func_02048b08(p[i]) != 0) return 1;
    }
    i++;
cond:
    if (i < 5) goto body;
    return 0;
}
