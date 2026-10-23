#include "types.h"
extern u32 data_0212f29c[];
u32 func_020a2aac(u32 m) {
    s32 i;
    i = 0;
    goto cond;
body:
    if ((m & (1 << i)) && data_0212f29c[i] != 0) {
        return 1;
    }
    i++;
cond:
    if (i < 4) goto body;
    return 0;
}
