#include "types.h"
extern u32 Efx_GetHandleStatus(void);
BOOL func_02049(u32 a)
{
    u32 r;
    if (a == 0) return 1;
    r = Efx_GetHandleStatus();
    return r ==  || r == 0;
}
