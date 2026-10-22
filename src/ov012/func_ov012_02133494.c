#include "types.h"

extern s32 func_020b204c(u32);

s32 func_ov012_02133494(u32 *self) {
    s32 i = 0;
    u32 z = 0;
    goto cond;
body:
    if (self[i + 1] != 0) {
        if (func_020b204c(self[i + 1]) == 0) return 0;
        self[i + 1] = z;
    }
    i++;
cond:
    if (i < 5) goto body;
    return 1;
}
