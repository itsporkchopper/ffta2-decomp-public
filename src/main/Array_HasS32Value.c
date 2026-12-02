#include "types.h"

s32 Array_HasS32Value(s32 value, s32 *tab, s32 n)
{
    s32 i = 0;
    s32 t;
    goto cond;
body:
    t = tab[i];
    if (t == value) return 1;
    i++;
cond:
    if (i < n) goto body;
    return 0;
}
