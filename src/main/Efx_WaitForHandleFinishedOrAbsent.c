#include "types.h"
typedef struct { u8 p[0xc]; void (*yieldCallback)(u32); } EfxTaskYieldView;
extern BOOL Efx_IsHandleFinishedOrAbsent(u32 handle);
void Efx_WaitForHandleFinishedOrAbsent(u32 effectHandle, EfxTaskYieldView *yieldTask)
{
    do { yieldTask->yieldCallback(1); } while (Efx_IsHandleFinishedOrAbsent(effectHandle) == 0);
}
