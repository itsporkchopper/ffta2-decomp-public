#include "types.h"
extern s32 func_020adbe4(void);
BOOL func_02047768(void)
{
    if (func_020adbe4() == 1) {
        return 1;
    }
    return func_020adbe4() == 0;
}
