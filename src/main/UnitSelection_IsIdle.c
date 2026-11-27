#include "types.h"
extern s32 func_020adbe4(void);
BOOL UnitSelection_IsIdle(void)
{
    if (func_020adbe4() == 1) {
        return 1;
    }
    return func_020adbe4() == 0;
}
