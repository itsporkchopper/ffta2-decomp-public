#include "types.h"

extern struct {
    u32 w0;
    u32 w4;
} gEfxSceneRuntimeControl;

u32 Efx_GetNewSpriteTextureXFlipEnabled(void)
{
    return gEfxSceneRuntimeControl.w4;
}
