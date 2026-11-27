#include "types.h"

extern s32 Efx_GetHandleStatus(void);

BOOL Efx_IsHandleFinished(void)
{
    if (Efx_GetHandleStatus() == 5) {
        return 1;
    }
    return 0;
}
