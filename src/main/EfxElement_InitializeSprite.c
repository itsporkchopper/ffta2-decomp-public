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

typedef struct {
    u8 pad0[0x12c];
    u16 f0 : 2;
    u16 releaseWhenFrameUnavailable : 1;
    u16 loopPlayback : 1;
    u16 u4 : 2;
    u16 flipXInitializationMode : 2;
    u16 flipYInitializationMode : 2;
    u16 randomizeInitialPlaybackOffset : 1;
    u16 u11 : 1;
    u16 useEmissionCountForInitialPlaybackOffset : 1;
    u16 u13 : 1;
    u16 randomizeColorCurveOffset : 1;
    u16 u15 : 1;
    u16 h12e;
    u8 pad130;
    u8 spriteSequenceResourceKey;
    u16 colorCurveOffsetRange;
    EfxSpriteFrameCountView *spriteResource;
    EfxSpriteSequenceInitializationView *spriteSequenceResource;
} EfxSpriteInitializationResourceView;

typedef struct {
    u8 pad0[0x10];
    EfxSpriteInitializationResourceView *resourceParameters;
    u8 pad14[0x250 - 0x14];
    u32 cachedPositionDeltaRotationZIndex;
    u16 colorCurveIndexOffset;
    u8 flipX;
    u8 flipY;
    u8 frameIndexOffset;
    u8 sequenceEntryIndex;
    u8 sequenceEntryProgress;
    u8 lastSequenceFrameEntryIndex;
    u8 sequenceEndMode;
    u8 textureXFlipEnabled;
} EfxSpriteElementInitializationView;

typedef struct {
    u8 pad0[0x18];
    u32 w18;
} S0;

typedef struct {
    u8 pad0[0x18];
    u32 emittedElementCount;
    u8 pad1c[0x108 - 0x1c];
    u8 alternatingFlipX : 1;
    u8 alternatingFlipY : 1;
} EfxSpriteEmissionNodeView;

extern s32 EfxElement_InitializeCommonState(EfxSpriteElementInitializationView *, EfxSpriteEmissionNodeView *);
extern void EfxElement_UpdateSpriteCurvesAndTransform(EfxSpriteElementInitializationView *);
extern s32 Rand_NextBelowForEffects(s32);
extern s32 FX_ModS32(u32, u32);
extern s32 Efx_GetNewSpriteTextureXFlipEnabled(void);

u32 EfxElement_InitializeSprite(EfxSpriteElementInitializationView *element, EfxSpriteEmissionNodeView *node)
{
    EfxSpriteInitializationResourceView *resourceParameters;
    EfxSpriteSequenceInitializationView *sequenceResource;
    u32 durationSum = 0;
    EfxSpriteSequenceEntryInitializationView *sequenceEntry;
    s32 sequenceEntryIndex;
    s32 remainingFrameEntries;

    if (EfxElement_InitializeCommonState(element, node) == 0) {
        return durationSum;
    }
    element->cachedPositionDeltaRotationZIndex = 0;
    EfxElement_UpdateSpriteCurvesAndTransform(element);
    element->flipX = 0;
    element->flipY = 0;
    resourceParameters = element->resourceParameters;
    if (resourceParameters->flipXInitializationMode == 1) {
        element->flipX = Rand_NextBelowForEffects(2);
    }
    if (resourceParameters->flipYInitializationMode == 1) {
        element->flipY = Rand_NextBelowForEffects(2);
    }
    if (resourceParameters->flipXInitializationMode == 2) {
        node->alternatingFlipX = node->alternatingFlipX ^ 1;
        element->flipX = node->alternatingFlipX;
    }
    if (resourceParameters->flipYInitializationMode == 2) {
        node->alternatingFlipY = node->alternatingFlipY ^ 1;
        element->flipY = node->alternatingFlipY;
    }
    if (resourceParameters->randomizeInitialPlaybackOffset) {
        if (resourceParameters->spriteSequenceResourceKey == 0) {
            element->frameIndexOffset = Rand_NextBelowForEffects(resourceParameters->spriteResource->logicalFrameCount);
        } else {
            sequenceResource = resourceParameters->spriteSequenceResource;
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
            element->sequenceEntryProgress = Rand_NextBelowForEffects(durationSum);
        }
    } else if (resourceParameters->useEmissionCountForInitialPlaybackOffset) {
        if (resourceParameters->spriteSequenceResourceKey == 0) {
            element->frameIndexOffset = FX_ModS32(node->emittedElementCount, resourceParameters->spriteResource->logicalFrameCount);
        } else {
            sequenceResource = resourceParameters->spriteSequenceResource;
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
            element->sequenceEntryProgress = durationSum;
        }
    } else {
        element->frameIndexOffset = 0xff;
        element->sequenceEntryProgress = 0;
    }
    if (resourceParameters->randomizeColorCurveOffset != 0) {
        element->colorCurveIndexOffset = Rand_NextBelowForEffects(resourceParameters->colorCurveOffsetRange);
    } else {
        element->colorCurveIndexOffset = 0;
    }
    element->sequenceEntryIndex = 0;
    element->lastSequenceFrameEntryIndex = 0;
    if (resourceParameters->loopPlayback == 0 && resourceParameters->releaseWhenFrameUnavailable != 0) {
        element->sequenceEndMode = 2;
    } else {
        element->sequenceEndMode = resourceParameters->loopPlayback;
    }
    element->textureXFlipEnabled = Efx_GetNewSpriteTextureXFlipEnabled() != 0;
    return 1;
}
