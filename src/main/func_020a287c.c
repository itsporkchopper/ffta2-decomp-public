#include "types.h"
extern u32 data_0211d03c[];
extern s32 func_02014120(u32, u32);
u32 func_020a287c(u32 p) {
    s32 i;
    if (p == 0) {
        return 0;
    }
    i = 0;
    goto cond;
body:
    if (func_02014120(data_0211d03c[i], p) == 0) {
        return 1;
    }
    i++;
cond:
    if (i < 0x14) goto body;
    return 0;
}
