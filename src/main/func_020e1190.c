#include "types.h"
extern s32 func_020e113c(void);
extern s32 func_020e11c4(void);
extern s32 func_020e18d0(void);
s32 func_020e1190(void)
{
    if (func_020e113c() != 0) {
        if (func_020e11c4() == 3) {
            if (func_020e18d0() != 0) return 1;
        }
    }
    return 0;
}
