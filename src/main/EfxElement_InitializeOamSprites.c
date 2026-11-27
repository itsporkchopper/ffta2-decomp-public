#include "types.h"

typedef struct {
    u8 pad[0x14];
    u32 spriteFramesAddress;
} EfxOamInitializationFrameTableView;

typedef struct {
    u8 pad[0x152];
    u8 oneBasedSpriteFrameIndex;
    u8 pad2[5];
    EfxOamInitializationFrameTableView *oamSpriteResource;
} EfxOamInitializationResourceView;

typedef struct {
    u8 pad[0x10];
    EfxOamInitializationResourceView *resourceParameters;
    u8 pad2[0x1f8 - 0x14];
    u8 pad3[0x10];
    u32 spriteFrameAddress;
    u32 f20c;
    u32 blendCoefficientA;
    u32 blendCoefficientB;
} EfxOamInitializationElementView;

extern s32 EfxElement_InitializeCommonState(void);
extern void EfxElement_UpdateOamSpriteCurves(EfxOamInitializationElementView *element);
extern s32 DualScreen3D_IsEnabled(void);
extern void Graphics_SetHBlankEffectsEnabled(s32 enableRequest);

s32 EfxElement_InitializeOamSprites(EfxOamInitializationElementView *element)
{
    EfxOamInitializationResourceView *resourceParameters;
    if (EfxElement_InitializeCommonState() == 0) {
        return 0;
    }
    resourceParameters = element->resourceParameters;
    if (resourceParameters->oamSpriteResource == 0 || resourceParameters->oneBasedSpriteFrameIndex == 0) {
        return 0;
    }
    element->spriteFrameAddress = resourceParameters->oamSpriteResource->spriteFramesAddress + (resourceParameters->oneBasedSpriteFrameIndex - 1) * 8;
    element->blendCoefficientA = 0;
    element->blendCoefficientB = 0;
    EfxElement_UpdateOamSpriteCurves(element);
    if (DualScreen3D_IsEnabled() != 0) {
        Graphics_SetHBlankEffectsEnabled(1);
    }
    return 1;
}
