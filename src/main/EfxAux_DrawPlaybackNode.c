#pragma opt_lifetimes off
#pragma opt_common_subs off
#include "types.h"

typedef struct {
    u8 pad0[0x38];
    u32 transformMatrixAddress;
    u32 modulationRgba;
    u8 pad40[4];
    u32 depthSortOffset;
    u16 f48_0 : 1;
    u16 f48_1 : 3;
    u8 pad4a[0x54 - 0x4a];
} EfxAuxPlaybackSpriteDrawParametersView;

typedef struct {
    u32 pad0[0x30 / 4];
    u32 translationX, translationY, translationZ, pad3c;
} EfxAuxPlaybackMatrixTranslationView;

typedef struct {
    u8 pad0[4];
    s8 *playbackIndicesByColorEntry;
    u8 pad8[0x10];
    s8 *resourceKeysByPlaybackEntry;
    u8 pad1c[4];
    u32 *spriteResources;
    u8 pad24[8];
    u32 *modulatedColors;
    u8 pad30[8];
    u32 *playbackDepthSortOffsets;
    EfxAuxPlaybackMatrixTranslationView *playbackTransformMatrices;
} EfxAuxPlaybackDrawStateView;

extern s32 EfxAux_FindPlaybackResourceIndex(EfxAuxPlaybackDrawStateView *, s32);
extern void MI_CpuFill8(void *, u32, u32);
extern void EfxAux_DrawSpriteFrame(u32, EfxAuxPlaybackSpriteDrawParametersView *, u32, u32);

void EfxAux_DrawPlaybackNode(EfxAuxPlaybackDrawStateView *playbackState, u32 *playbackNodeWords, s32 colorEntryIndex, u32 useTilePlayback)
{
    EfxAuxPlaybackSpriteDrawParametersView drawParameters;
    s32 playbackEntryIndex, resourceEntryIndex;

    playbackEntryIndex = playbackState->playbackIndicesByColorEntry[colorEntryIndex];
    resourceEntryIndex = EfxAux_FindPlaybackResourceIndex(playbackState, playbackState->resourceKeysByPlaybackEntry[playbackEntryIndex]);
    MI_CpuFill8(&drawParameters, 0, 0x54);
    drawParameters.modulationRgba = playbackState->modulatedColors[colorEntryIndex];
    if (useTilePlayback != 0) {
        playbackState->playbackTransformMatrices[playbackEntryIndex].translationX = playbackNodeWords[4];
        playbackState->playbackTransformMatrices[playbackEntryIndex].translationY = playbackNodeWords[5];
        playbackState->playbackTransformMatrices[playbackEntryIndex].translationZ = playbackNodeWords[6];
    } else {
        playbackState->playbackTransformMatrices[playbackEntryIndex].translationX = playbackNodeWords[3];
        playbackState->playbackTransformMatrices[playbackEntryIndex].translationY = playbackNodeWords[4];
        playbackState->playbackTransformMatrices[playbackEntryIndex].translationZ = playbackNodeWords[5];
    }
    drawParameters.transformMatrixAddress = (u32)&playbackState->playbackTransformMatrices[playbackEntryIndex];
    drawParameters.f48_1 = 3;
    drawParameters.depthSortOffset = playbackState->playbackDepthSortOffsets[playbackEntryIndex];
    EfxAux_DrawSpriteFrame(playbackState->spriteResources[resourceEntryIndex], &drawParameters, 0, useTilePlayback);
}
