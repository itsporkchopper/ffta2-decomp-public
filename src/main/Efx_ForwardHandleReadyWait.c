#include "types.h"
extern void Efx_WaitForHandleReadyOrAbsent(u32 effectHandle, void *yieldTask);
void Efx_ForwardHandleReadyWait(u32 effectHandle, void *yieldTask)
{
    Efx_WaitForHandleReadyOrAbsent(effectHandle, yieldTask);
}
