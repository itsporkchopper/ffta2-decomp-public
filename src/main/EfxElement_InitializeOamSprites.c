#include "types.h"

typedef struct {
    u8 pad[0x14];
    u32 spriteFramesAddress;
} EfxOamInitializationFrameTableView;

#include "efx_element.h"

extern void EfxElement_UpdateOamSpriteCurves(EfxOamSpriteElement *element);
extern s32 DualScreen3D_IsEnabled(void);
extern void Graphics_SetHBlankEffectsEnabled(s32 enableRequest);

s32 EfxElement_InitializeOamSprites(EfxOamSpriteElement *element, struct EfxNode *node, s32 emissionInputFx12)
{
    EfxOamSpriteElementResource *resourceParameters;
    if (EfxElement_InitializeCommonState(&element->base, node, emissionInputFx12) == 0) {
        return 0;
    }
    resourceParameters = (EfxOamSpriteElementResource *)element->base.elementResource;
    if (resourceParameters->oamSpriteResource == 0 || resourceParameters->frameNumber == 0) {
        return 0;
    }
    element->spriteFrame = (u8 *)(((EfxOamInitializationFrameTableView *)resourceParameters->oamSpriteResource)->spriteFramesAddress + (resourceParameters->frameNumber - 1) * 8);
    element->blendCoefficientA = 0;
    element->blendCoefficientB = 0;
    EfxElement_UpdateOamSpriteCurves(element);
    if (DualScreen3D_IsEnabled() != 0) {
        Graphics_SetHBlankEffectsEnabled(1);
    }
    return 1;
}
