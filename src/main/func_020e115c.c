#include "types.h"
extern s32 func_020e113c(void);
extern s32 func_020e11c4(void);
extern s32 func_020e18d0(void);
s32 func_020e115c(void)
{
    if (func_020e113c() == 0) {
        if (func_020e11c4() == 6) {
            if (func_020e18d0() != 0) return 1;
        }
    }
    return 0;
}
