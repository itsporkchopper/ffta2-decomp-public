#include "types.h"

extern void Graphics_TraverseDisplayInstance(void *a, void *b, void *c, void *d, void *e, s32 f, s32 g, s32 h);
extern void Graphics_DrawDisplayNodeTextureRects(void);

void Graphics_DrawDisplayInstance(void *displayInstance, void *parentTransform, void *animationVariantId, void *animationTimeBits, s32 paletteTransfersEnabled, s32 drawDepthBias)
{
    Graphics_TraverseDisplayInstance(displayInstance, parentTransform, animationVariantId, animationTimeBits, Graphics_DrawDisplayNodeTextureRects, 0, paletteTransfersEnabled, drawDepthBias);
}
