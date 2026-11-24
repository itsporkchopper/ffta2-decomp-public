#include "types.h"
extern u32 Efx_GetHandleStatus(void);
BOOL Efx_IsHandleFinishedOrAbsent(u32 a)
{
    u32 r;
    if (a == 0) return 1;
    r = Efx_GetHandleStatus();
    return r == 5 || r == 0;
}
