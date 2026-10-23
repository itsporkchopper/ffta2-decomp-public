#include "types.h"

extern u32 data_02130fc8[];

s32 func_020b204c(u32 x)
{
    u32 *g = data_02130fc8;
    s32 i = 0;
    u32 v;

    if (x != 0) goto l2;
    goto c1;
b1:
    if (g[i] != 0) {
        return 0;
    }
    i++;
c1:
    if (i < 0x1c) goto b1;
    v = 0;
    goto end;
b2:
    v = g[i];
    if (v != 0 && x == v) {
        return 0;
    }
    i++;
l2:
    if (i < 0x1c) goto b2;
end:
    return 1;
}
