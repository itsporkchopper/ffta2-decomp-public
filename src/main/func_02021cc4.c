#include "types.h"

extern s32 func_02027de8(void);

BOOL func_02021cc4(void)
{
    if (func_02027de8() == 5) {
        return 1;
    }
    return 0;
}
