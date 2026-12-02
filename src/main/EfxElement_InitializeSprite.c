#include "types.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[6];
    u8 entryKind;
    u8 duration;
    u8 pad_a[6];
} EfxSpriteSequenceEntryInitializationView;

typedef struct {
    u8 pad0[0x10];
    u16 entryCount;
    u8 pad12[6];
    EfxSpriteSequenceEntryInitializationView *entries;
} EfxSpriteSequenceInitializationView;

typedef struct {
    u8 pad0[0x20];
    u32 logicalFrameCount;
} EfxSpriteFrameCountView;

#include "efx_element.h"

typedef struct {
    u8 pad0[0x18];
    u32 w18;
} S0;

#include "efx_node.h"

extern s32 EfxElement_InitializeCommonState(EfxElement *, EfxNode *, s32 emissionInputFx12);
extern void EfxElement_UpdateSpriteCurvesAndTransform(EfxSpriteElement *);
extern s32 Rand_NextBelowForEffects(s32);
extern s32 FX_ModS32(u32, u32);
extern s32 Efx_GetNewSpriteTextureXFlipEnabled(void);

u32 EfxElement_InitializeSprite(EfxSpriteElement *element, EfxNode *node, s32 emissionInputFx12)
{
    EfxSpriteElementResource *resourceParameters;
    EfxSpriteSequenceInitializationView *sequenceResource;
    u32 durationSum = 0;
    EfxSpriteSequenceEntryInitializationView *sequenceEntry;
    s32 sequenceEntryIndex;
    s32 remainingFrameEntries;

    if (EfxElement_InitializeCommonState(&element->base, node, emissionInputFx12) == 0) {
        return durationSum;
    }
    element->cachedRotationZ = 0;
    EfxElement_UpdateSpriteCurvesAndTransform(element);
    element->flipX = 0;
    element->flipY = 0;
    resourceParameters = (EfxSpriteElementResource *)element->base.elementResource;
    if (resourceParameters->flipXMode == 1) {
        element->flipX = Rand_NextBelowForEffects(2);
    }
    if (resourceParameters->flipYMode == 1) {
        element->flipY = Rand_NextBelowForEffects(2);
    }
    if (resourceParameters->flipXMode == 2) {
        node->alternatingFlipX = node->alternatingFlipX ^ 1;
        element->flipX = node->alternatingFlipX;
    }
    if (resourceParameters->flipYMode == 2) {
        node->alternatingFlipY = node->alternatingFlipY ^ 1;
        element->flipY = node->alternatingFlipY;
    }
    if (resourceParameters->randomInitialFrame) {
        if (resourceParameters->spriteSequenceNumber == 0) {
            element->frameIndexOffset = Rand_NextBelowForEffects(((EfxSpriteFrameCountView *)resourceParameters->spriteResource)->logicalFrameCount);
        } else {
            sequenceResource = (EfxSpriteSequenceInitializationView *)resourceParameters->spriteSequenceResource;
            sequenceEntryIndex = 0;
            goto c1;
b1:
            sequenceEntry = &sequenceResource->entries[sequenceEntryIndex];
            sequenceEntryIndex++;
            if (sequenceEntry->entryKind == 0) {
                durationSum += sequenceEntry->duration;
            }
c1:
            if (sequenceEntryIndex < sequenceResource->entryCount) goto b1;
            element->playback.entryProgress = Rand_NextBelowForEffects(durationSum);
        }
    } else if (resourceParameters->initialFrameFromEmissionIndex) {
        if (resourceParameters->spriteSequenceNumber == 0) {
            element->frameIndexOffset = FX_ModS32(node->emittedElementCount, ((EfxSpriteFrameCountView *)resourceParameters->spriteResource)->logicalFrameCount);
        } else {
            sequenceResource = (EfxSpriteSequenceInitializationView *)resourceParameters->spriteSequenceResource;
            remainingFrameEntries = FX_ModS32(node->emittedElementCount, sequenceResource->entryCount);
            sequenceEntryIndex = 0;
            goto c2;
b2:
            sequenceEntry = &sequenceResource->entries[sequenceEntryIndex];
            if (sequenceEntry->entryKind == 0) {
                if (--remainingFrameEntries < 0) goto out;
                durationSum += sequenceEntry->duration;
            }
            sequenceEntryIndex++;
c2:
            if (sequenceEntryIndex < sequenceResource->entryCount) goto b2;
out:
            element->playback.entryProgress = durationSum;
        }
    } else {
        element->frameIndexOffset = 0xff;
        element->playback.entryProgress = 0;
    }
    if (resourceParameters->randomColorStart != 0) {
        element->colorCurveIndexOffset = Rand_NextBelowForEffects(resourceParameters->colorStartRange);
    } else {
        element->colorCurveIndexOffset = 0;
    }
    element->playback.entryIndex = 0;
    element->playback.lastFrameEntryIndex = 0;
    if (resourceParameters->loopPlayback == 0 && resourceParameters->releaseWhenFrameUnavailable != 0) {
        element->playback.endMode = 2;
    } else {
        element->playback.endMode = resourceParameters->loopPlayback;
    }
    element->textureXFlipEnabled = Efx_GetNewSpriteTextureXFlipEnabled() != 0;
    return 1;
}
