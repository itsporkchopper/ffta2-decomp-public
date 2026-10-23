#include "types.h"

extern s32 func_02100c70(void);

BOOL func_02100c54(void)
{
    BOOL r = 0;
    if (func_02100c70() != 0) {
        r = 1;
    }
    return r;
}
