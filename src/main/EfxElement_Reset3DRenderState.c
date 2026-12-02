#include "types.h"
#include "efx_element.h"
#include "dual_screen_3d_state.h"
extern void G3X_SetClearColor(u32 color, u32 alpha, u16 depth, u32 polygonId, u32 fogEnabled);
void EfxElement_Reset3DRenderState(EfxDualScreen3DElement *element)
{
    if (((EfxDualScreen3DElementResource *)element->base.elementResource)->drawAsTransformedQuad != 0) return;
    DualScreen3D_InitRenderState();
    G3X_SetClearColor(0, 0x1f, 0x7fff, 0x3f, 0);
}
