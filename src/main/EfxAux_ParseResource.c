#include "types.h"

typedef struct {
    u32 *keyframeWords;
    u8 pad[8];
    u8 keyframeCount;
} EfxAuxRotationXTrackPrefixView;

typedef struct {
    u8 *entryColorCurves;
    u8 *playbackIndicesByColorEntry;
    u8 *playbackRotationCurves;
    u8 *playbackScaleCurves;
    u8 *playbackDepthSortCurves;
    u8 *playbackColorCurves;
    u8 *resourceKeysByPlaybackEntry;
    u8 *resourceCodes;
    u32 *spriteResources;
    u8 colorEntryCount;
    u8 playbackEntryCount;
    u8 resourceEntryCount;
    u8 pad[0x44 - 0x27];
} EfxAuxParsedPlaybackResourceState;

extern void *Mem_AllocByCategory(u32, u32);
extern void MI_CpuFill8(void *, u32, u32);
extern u8 *EfxAux_ReadColorCurve(void *, u8 *);
extern u8 *EfxAux_ReadVectorCurve(void *, u8 *);
extern u8 *EfxAux_ReadScalarTrack(void *, u8 *);
extern u32 Efx_FindResourceNodeByKeyParts(u32, u32, u32);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
EfxAuxParsedPlaybackResourceState *EfxAux_ParseResource(u8 *serializedCursor, u32 useTilePlaybackResources)
{
    s32 entryIndex;
    u32 *rotationXKeyframeWords;
    s32 keyframeValueWordIndex;
    s32 keyframeIndex;
    EfxAuxParsedPlaybackResourceState *playbackState;

    playbackState = Mem_AllocByCategory(0x44, 0);
    MI_CpuFill8(playbackState, 0, 0x44);
    playbackState->colorEntryCount = *serializedCursor++;
    if (playbackState->colorEntryCount != 0) {
        playbackState->entryColorCurves = Mem_AllocByCategory(playbackState->colorEntryCount * 0x44, 0);
        MI_CpuFill8(playbackState->entryColorCurves, 0, playbackState->colorEntryCount * 0x44);
        playbackState->playbackIndicesByColorEntry = Mem_AllocByCategory(playbackState->colorEntryCount, 0);
        MI_CpuFill8(playbackState->playbackIndicesByColorEntry, 0, playbackState->colorEntryCount);
        entryIndex = 0;
        goto c1;
    b1:
        serializedCursor = EfxAux_ReadColorCurve(playbackState->entryColorCurves + entryIndex * 0x44, serializedCursor);
        playbackState->playbackIndicesByColorEntry[entryIndex] = *serializedCursor - 1;
        serializedCursor++;
        entryIndex++;
    c1:
        if (entryIndex < playbackState->colorEntryCount) goto b1;
    }
    playbackState->playbackEntryCount = *serializedCursor++;
    if (playbackState->playbackEntryCount != 0) {
        playbackState->playbackRotationCurves = Mem_AllocByCategory(playbackState->playbackEntryCount * 0x34, 0);
        MI_CpuFill8(playbackState->playbackRotationCurves, 0, playbackState->playbackEntryCount * 0x34);
        playbackState->playbackScaleCurves = Mem_AllocByCategory(playbackState->playbackEntryCount * 0x34, 0);
        MI_CpuFill8(playbackState->playbackScaleCurves, 0, playbackState->playbackEntryCount * 0x34);
        playbackState->playbackDepthSortCurves = Mem_AllocByCategory(playbackState->playbackEntryCount << 4, 0);
        MI_CpuFill8(playbackState->playbackDepthSortCurves, 0, playbackState->playbackEntryCount << 4);
        playbackState->playbackColorCurves = Mem_AllocByCategory(playbackState->playbackEntryCount * 0x44, 0);
        MI_CpuFill8(playbackState->playbackColorCurves, 0, playbackState->playbackEntryCount * 0x44);
        playbackState->resourceKeysByPlaybackEntry = Mem_AllocByCategory(playbackState->playbackEntryCount, 0);
        MI_CpuFill8(playbackState->resourceKeysByPlaybackEntry, 0, playbackState->playbackEntryCount);
        entryIndex = 0;
        goto c2;
    b2:
        serializedCursor = EfxAux_ReadVectorCurve(playbackState->playbackRotationCurves + entryIndex * 0x34, serializedCursor);
        serializedCursor = EfxAux_ReadVectorCurve(playbackState->playbackScaleCurves + entryIndex * 0x34, serializedCursor);
        serializedCursor = EfxAux_ReadScalarTrack(playbackState->playbackDepthSortCurves + entryIndex * 16, serializedCursor);
        serializedCursor = EfxAux_ReadColorCurve(playbackState->playbackColorCurves + entryIndex * 0x44, serializedCursor);
        playbackState->resourceKeysByPlaybackEntry[entryIndex] = *serializedCursor - 1;
        serializedCursor++;
        entryIndex++;
    c2:
        if (entryIndex < playbackState->playbackEntryCount) goto b2;
    }
    playbackState->resourceEntryCount = *serializedCursor++;
    if (playbackState->resourceEntryCount != 0) {
        playbackState->resourceCodes = Mem_AllocByCategory(playbackState->resourceEntryCount, 0);
        MI_CpuFill8(playbackState->resourceCodes, 0, playbackState->resourceEntryCount);
        playbackState->spriteResources = Mem_AllocByCategory(playbackState->resourceEntryCount << 2, 0);
        MI_CpuFill8(playbackState->spriteResources, 0, playbackState->resourceEntryCount << 2);
        entryIndex = 0;
        goto c3;
    b3:
        playbackState->resourceCodes[entryIndex] = *serializedCursor++;
        if (useTilePlaybackResources != 0) {
            if (playbackState->resourceCodes[entryIndex] == 1) {
                playbackState->spriteResources[entryIndex] = Efx_FindResourceNodeByKeyParts(0, 0x50, 5);
            } else if (playbackState->resourceCodes[entryIndex] == 3) {
                playbackState->spriteResources[entryIndex] = Efx_FindResourceNodeByKeyParts(0, 0x50, 1);
            }
        } else {
            playbackState->spriteResources[entryIndex] = Efx_FindResourceNodeByKeyParts(0, 0x50, 6);
        }
        entryIndex++;
    c3:
        if (entryIndex < playbackState->resourceEntryCount) goto b3;
    }
    if (useTilePlaybackResources != 0) {
        entryIndex = 0;
        goto c4;
    b4:
        {
            EfxAuxRotationXTrackPrefixView *rotationXTrack = (EfxAuxRotationXTrackPrefixView *)(playbackState->playbackRotationCurves + entryIndex * 0x34);
            keyframeIndex = 0;
            goto c5;
        b5:
            rotationXKeyframeWords = rotationXTrack->keyframeWords;
            keyframeValueWordIndex = keyframeIndex * 2 + 1;
            rotationXKeyframeWords[keyframeValueWordIndex] += 0x1555;
            keyframeIndex++;
        c5:
            if (keyframeIndex < rotationXTrack->keyframeCount) goto b5;
        }
        entryIndex++;
    c4:
        if (entryIndex < playbackState->playbackEntryCount) goto b4;
    }
    return playbackState;
}
