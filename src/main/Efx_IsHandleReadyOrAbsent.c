#include "types.h"
extern u32 Efx_GetHandleStatus(void);
BOOL Efx_IsHandleReadyOrAbsent(u32 a)
{
    u32 r;
    if (a == 0) return 1;
    r = Efx_GetHandleStatus();
    return r == 2 || r == 0;
}
