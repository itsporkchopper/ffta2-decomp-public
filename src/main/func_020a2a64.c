#include "types.h"
extern u32 data_0212f29c[];
extern void func_020423a0(u32);
void func_020a2a64(u32 m) {
    s32 i;
    i = 0;
    goto cond;
body:
    if ((m & (1 << i)) && data_0212f29c[i] != 0) {
        func_020423a0(data_0212f29c[i]);
        data_0212f29c[i] = 0;
    }
    i++;
cond:
    if (i < 4) goto body;
}
