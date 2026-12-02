#include "types.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#include "efx_element.h"
extern void EfxElement_UpdatePositionHistoryAndChannels(EfxRibbonElement *);
extern s32 Rand_NextBelow(u32);
s32 EfxElement_InitializeRibbonSegments(EfxRibbonElement *element, struct EfxNode *node, s32 emissionInputFx12)
{
    EfxRibbonElementResource *resourceParameters;
    s32 i;
    if (EfxElement_InitializeCommonState(&element->base, node, emissionInputFx12) == 0) return 0;
    resourceParameters = (EfxRibbonElementResource *)element->base.elementResource;
    EfxElement_UpdatePositionHistoryAndChannels(element);
    i = 1;
    goto c1;
b1: element->positionHistoryX[i] = element->positionHistoryX[0];
    element->positionHistoryY[i] = element->positionHistoryY[0];
    i++;
c1: if (i < 0x80) goto b1;
    i = 1;
    goto c2;
b2: element->ribbonPointX[i] = element->ribbonPointX[0];
    element->ribbonPointY[i] = element->ribbonPointY[0];
    i++;
c2: if (i < resourceParameters->pointCount) goto b2;
    i = 0;
    goto c3;
b3: {
        EfxElementComponentResource *componentResource = &resourceParameters->components[i];
        if (componentResource->randomUOffsetBound == 0) element->componentTextureOffsets[i].u = 0;
        else element->componentTextureOffsets[i].u = Rand_NextBelow(componentResource->randomUOffsetBound);
        if (componentResource->randomVOffsetBound == 0) element->componentTextureOffsets[i].v = 0;
        else element->componentTextureOffsets[i].v = Rand_NextBelow(componentResource->randomVOffsetBound);
    }
    i++;
c3: if (i < EFX_RIBBON_ELEMENT_COMPONENT_COUNT) goto b3;
    return 1;
}
