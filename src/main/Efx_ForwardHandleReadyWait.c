#include "types.h"
extern void Efx_WaitForHandleReadyOrAbsent();
void Efx_ForwardHandleReadyWait(void)
{
    Efx_WaitForHandleReadyOrAbsent();
}
