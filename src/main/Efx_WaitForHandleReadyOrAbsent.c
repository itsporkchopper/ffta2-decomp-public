#include "types.h"
typedef struct { u8 p[0xc]; void (*yieldCallback)(u32); } EfxTaskYieldView;
extern BOOL Efx_IsHandleReadyOrAbsent(u32 handle);
void Efx_WaitForHandleReadyOrAbsent(u32 effectHandle, EfxTaskYieldView *yieldTask)
{
    do { yieldTask->yieldCallback(1); } while (Efx_IsHandleReadyOrAbsent(effectHandle) == 0);
}
