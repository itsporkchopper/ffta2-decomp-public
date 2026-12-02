#include "types.h"

typedef struct {
    u8 pad[8];
    u32 rootDisplayNode;
} DisplayInstanceView;

extern void Graphics_TraverseAnimatedDisplayNodes(void *displayInstance, void *parentTransform, u32 displayNode, void *animationVariantId, void *animationTime, s32 inheritedAlpha, s32 defaultDrawCallback, s32 h, s32 i, s32 j);

void Graphics_TraverseDisplayInstance(DisplayInstanceView *displayInstance, void *parentTransform, void *animationVariantId, void *animationTimeBits, s32 defaultDrawCallback, s32 f, s32 paletteTransfersEnabled, s32 drawDepthBias)
{
    Graphics_TraverseAnimatedDisplayNodes(displayInstance, parentTransform, displayInstance->rootDisplayNode, animationVariantId, animationTimeBits, 0x1f, defaultDrawCallback, f, paletteTransfersEnabled, drawDepthBias);
}
