#include "types.h"
extern void Efx_SetSceneRuntimeState(u32 a);
s32 func_0209f0f8(void *s, u8 *a) {
    Efx_SetSceneRuntimeState(a[2] != 0 ? 2 : 1);
    return 0x10;
}
