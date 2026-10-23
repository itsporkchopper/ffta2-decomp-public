#include "types.h"

extern void **func_020bca88(void);
extern u8 *func_020b4e18(void *p, u32 n);

void *func_020ba268(u32 a, u32 b)
{
    void **tab;
    u8 *t;
    s32 i;

    tab = func_020bca88();
    i = 0;
    goto cond;
body:
    if (tab[i] != 0) {
        t = func_020b4e18(tab[i], 1);
        if (t[8] == a && t[9] == b) return tab[i];
    }
    i++;
cond:
    if (i < 0x12) goto body;
    return 0;
}
