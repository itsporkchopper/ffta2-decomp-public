#pragma opt_propagation off
#pragma opt_lifetimes off
#include "types.h"
#include "efx_node.h"
extern s32 EfxElement_InitializeCommonState(EfxElement *element, EfxNode *emittingNode, s32 emissionInputFx12);
extern void EfxElement_UpdateMeshCurvesAndTransform(EfxMeshElement *element);
extern s32 Rand_NextBelow(s32 rangeLimit);
extern s32 Rand_NextBelowForEffects(s32 rangeLimit);
#pragma opt_strength_reduction off
#pragma opt_common_subs off
s32 EfxElement_InitializeMesh(EfxMeshElement *element, EfxNode *emittingNode, s32 emissionInputFx12)
{
    u8 *secondTextureParameterBoundBase;
    s32 zeroTextureOffset;
    u8 *firstTextureParameterBoundBase;
    EfxMeshElementResource *elementResource;
    s32 scanIndex;
    s32 componentResourceByteOffset;
    if (EfxElement_InitializeCommonState(&element->base, emittingNode, emissionInputFx12) == 0) return 0;
    EfxElement_UpdateMeshCurvesAndTransform(element);
    elementResource = (EfxMeshElementResource *)element->base.elementResource;
    firstTextureParameterBoundBase = (u8 *)&elementResource->components[0].randomUOffsetBound;
    secondTextureParameterBoundBase = (u8 *)&elementResource->components[0].randomVOffsetBound;
    scanIndex = 0;
    zeroTextureOffset = 0;
    goto cond;
body:
    {
        componentResourceByteOffset = scanIndex * sizeof(EfxElementComponentResource);
        if (*(s32 *)(firstTextureParameterBoundBase + componentResourceByteOffset) == 0) element->componentTextureOffsets[scanIndex].u = zeroTextureOffset;
        else element->componentTextureOffsets[scanIndex].u = Rand_NextBelow(*(s32 *)(firstTextureParameterBoundBase + componentResourceByteOffset));
        if (*(s32 *)(secondTextureParameterBoundBase + componentResourceByteOffset) == 0) element->componentTextureOffsets[scanIndex].v = 0;
        else element->componentTextureOffsets[scanIndex].v = Rand_NextBelow(*(s32 *)(secondTextureParameterBoundBase + componentResourceByteOffset));
    }
    scanIndex++;
cond:
    if (scanIndex < 2) {
        zeroTextureOffset = 0;
        goto body;
    }
    if (elementResource->randomMesh) {
        if (elementResource->randomMeshBound <= 1) {
            element->meshResourceIndex = 0;
        } else {
            element->meshResourceIndex = Rand_NextBelowForEffects(elementResource->randomMeshBound);
            if (elementResource->meshResources[element->meshResourceIndex] == 0) {
                scanIndex = 0;
                goto c2;
b2:
                if (elementResource->meshResources[scanIndex] != 0) {
                    element->meshResourceIndex = scanIndex;
                    return 1;
                }
                scanIndex++;
c2:
                if (scanIndex < 0x20) goto b2;
                element->meshResourceIndex = 0;
            }
        }
    }
    return 1;
}
#pragma opt_strength_reduction reset
