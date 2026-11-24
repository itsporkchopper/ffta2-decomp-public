#include "types.h"

extern void *Unit_GetProperty(u8 *p, s32 n);
extern s32 func_020b9054(u8 *p);

s32 func_020b9268(u8 *p, u32 n)
{
    if (p != 0 && (s32)n > 0) {
        n = (n + Unit_GetProperty(p, 15));
        goto cond;
    body:
        if (func_020b9054(p) == 0) {
            n = 99;
            goto fin;
        }
        n -= 100;
    cond:
        if (n > 99) goto body;
    fin:
        if (n > 99) n = 99;
        p[0x1b] = n;
    }
    return 0;
}
