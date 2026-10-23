#include "types.h"

extern s32 func_02085850(void);
extern s32 func_020a38e8(s32, s32);

s32 func_0208582c(u32 n)
{
    if (n <= 1) {
        return 0;
    }
    return func_020a38e8(func_02085850(), n - 2);
}
