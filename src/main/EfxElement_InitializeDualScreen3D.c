#include "types.h"
#include "efx_element.h"
#include "dual_screen_3d_state.h"
extern void EfxElement_UpdateDualScreen3DState(EfxDualScreen3DElement *);
s32 EfxElement_InitializeDualScreen3D(EfxDualScreen3DElement *element, struct EfxNode *node, s32 emissionInputFx12)
{
    if (EfxElement_InitializeCommonState(&element->base, node, emissionInputFx12) == 0) return 0;
    if (((EfxDualScreen3DElementResource *)element->base.elementResource)->drawAsTransformedQuad == 0) DualScreen3D_InitRenderState();
    element->captureBlendCoefficientA = 0;
    element->captureBlendCoefficientB = 0;
    EfxElement_UpdateDualScreen3DState(element);
    return 1;
}
