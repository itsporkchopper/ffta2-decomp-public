#include "types.h"
extern void Efx_SetHandlePlaybackState(u32, u32);
extern void func_02027eb4(u32, u32);
void func_020d0f1c(u32 a, u32 b)
{
    if (b != 0) {
        Efx_SetHandlePlaybackState(a, 1);
        func_02027eb4(a, 0);
    } else {
        Efx_SetHandlePlaybackState(a, 0);
        func_02027eb4(a, 1);
    }
}
