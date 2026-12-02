#include "types.h"
extern u32 Efx_GetHandleStatus(u32 handle);
BOOL Efx_IsHandleFinishedOrAbsent(u32 handle)
{
    u32 handleStatus;
    if (handle == 0) return 1;
    handleStatus = Efx_GetHandleStatus(handle);
    return handleStatus == 5 || handleStatus == 0;
}
