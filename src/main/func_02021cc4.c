#include "types.h"

extern s32 Efx_GetHandleStatus(void);

BOOL func_02021cc4(void)
{
    if (Efx_GetHandleStatus() == 5) {
        return 1;
    }
    return 0;
}
