#pragma opt_propagation off
#pragma opt_lifetimes off
#include "types.h"
typedef struct { s32 firstTextureParameterOffset; s32 secondTextureParameterOffset; } EfxMeshComponentTextureParameterOffsetPair;
typedef struct { u8 pad[0x4d0]; u8 pad4 : 4; u8 useSelectedMeshForComponents : 1; u8 meshSelectionRandomBound; } EfxMeshInitializationSelectionView;
typedef struct { u8 pad0[0x10]; u8 *elementResource; u8 pad1[0x250 - 0x14]; s32 meshResourceIndex; EfxMeshComponentTextureParameterOffsetPair componentTextureParameterOffsets[2]; } EfxMeshInitializationAccessView;
extern s32 EfxElement_InitializeCommonState(EfxMeshInitializationAccessView *element, void *emittingNode, s32 emissionInputFx12);
extern void EfxElement_UpdateMeshCurvesAndTransform(EfxMeshInitializationAccessView *element);
extern s32 Rand_NextBelow(s32 rangeLimit);
extern s32 Rand_NextBelowForEffects(s32 rangeLimit);
#pragma opt_strength_reduction off
#pragma opt_common_subs off
s32 EfxElement_InitializeMesh(EfxMeshInitializationAccessView *element, void *emittingNode, s32 emissionInputFx12)
{
    u8 *secondTextureParameterBoundBase;
    s32 z1;
    u8 *firstTextureParameterBoundBase;
    u8 *elementResource;
    s32 scanIndex;
    s32 componentResourceByteOffset;
    if (EfxElement_InitializeCommonState(element, emittingNode, emissionInputFx12) == 0) return 0;
    EfxElement_UpdateMeshCurvesAndTransform(element);
    elementResource = element->elementResource;
    firstTextureParameterBoundBase = elementResource + 0x1fc;
    secondTextureParameterBoundBase = elementResource + 0x200;
    scanIndex = 0;
    z1 = 0;
    goto cond;
body:
    {
        componentResourceByteOffset = scanIndex * 0xd8;
        if (*(s32 *)(firstTextureParameterBoundBase + componentResourceByteOffset) == 0) element->componentTextureParameterOffsets[scanIndex].firstTextureParameterOffset = z1;
        else element->componentTextureParameterOffsets[scanIndex].firstTextureParameterOffset = Rand_NextBelow(*(s32 *)(firstTextureParameterBoundBase + componentResourceByteOffset));
        if (*(s32 *)(secondTextureParameterBoundBase + componentResourceByteOffset) == 0) element->componentTextureParameterOffsets[scanIndex].secondTextureParameterOffset = 0;
        else element->componentTextureParameterOffsets[scanIndex].secondTextureParameterOffset = Rand_NextBelow(*(s32 *)(secondTextureParameterBoundBase + componentResourceByteOffset));
    }
    scanIndex++;
cond:
    if (scanIndex < 2) {
        z1 = 0;
        goto body;
    }
    if (((EfxMeshInitializationSelectionView *)elementResource)->useSelectedMeshForComponents) {
        if (((EfxMeshInitializationSelectionView *)elementResource)->meshSelectionRandomBound <= 1) {
            element->meshResourceIndex = 0;
        } else {
            element->meshResourceIndex = Rand_NextBelowForEffects(((EfxMeshInitializationSelectionView *)elementResource)->meshSelectionRandomBound);
            if (*(s32 *)(elementResource + 0x4e0 + element->meshResourceIndex * 4) == 0) {
                scanIndex = 0;
                goto c2;
b2:
                if (*(s32 *)(elementResource + 0x4e0 + scanIndex * 4) != 0) {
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
