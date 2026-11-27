#include "types.h"
extern void Efx_SetSceneRuntimeState(u32 a);
s32 EventScript_OpSetEfxSceneRuntimeState(void *s, u8 *a) {
    Efx_SetSceneRuntimeState(a[2] != 0 ? 2 : 1);
    return 0x10;
}
