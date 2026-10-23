#include "types.h"
extern u32 data_0212f29c[];
extern u32 func_02042268(u32);
u32 func_020a2a14(u32 m) {
    s32 i;
    i = 0;
    goto cond;
body:
    if ((m & (1 << i)) && data_0212f29c[i] != 0) {
        if (func_02042268(data_0212f29c[i]) == 0) {
            return 0;
        }
    }
    i++;
cond:
    if (i < 4) goto body;
    return 1;
}
