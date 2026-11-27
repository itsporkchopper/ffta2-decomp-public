#include "types.h"

extern struct {
    u32 w0;
    u32 w4;
} gEfxSceneRuntimeControl;

void Efx_SetNewSpriteTextureXFlipEnabled(u32 v)
{
    gEfxSceneRuntimeControl.w4 = v;
}
