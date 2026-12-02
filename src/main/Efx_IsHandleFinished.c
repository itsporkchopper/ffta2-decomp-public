#include "types.h"

extern s32 Efx_GetHandleStatus(u32 handle);

BOOL Efx_IsHandleFinished(u32 handle)
{
    if (Efx_GetHandleStatus(handle) == 5) {
        return 1;
    }
    return 0;
}
