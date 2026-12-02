#include "types.h"

typedef struct {
    u8 pad0[0x24];
    u8 colorEntryCount;
    u8 playbackEntryCount;
    u8 n26;
    u8 pad27;
    u32 evaluationIndex;
    u8 *modulatedColors;
    u8 *playbackRotations;
    u8 *playbackScales;
    u8 *playbackDepthSortOffsets;
    u8 *playbackTransformMatrices;
} EfxAuxPlaybackResourceStateView;

extern void *Mem_AllocByCategory(u32, u32);
extern void MI_CpuFill8(void *, u32, u32);

void EfxAux_AllocPlaybackBuffers(EfxAuxPlaybackResourceStateView *playbackState)
{
    playbackState->evaluationIndex = 0;
    if (playbackState->colorEntryCount != 0) {
        playbackState->modulatedColors = Mem_AllocByCategory(playbackState->colorEntryCount << 2, 0);
        MI_CpuFill8(playbackState->modulatedColors, 0, playbackState->colorEntryCount << 2);
    }
    if (playbackState->playbackEntryCount == 0) return;
    playbackState->playbackRotations = Mem_AllocByCategory(playbackState->playbackEntryCount << 4, 0);
    MI_CpuFill8(playbackState->playbackRotations, 0, playbackState->playbackEntryCount << 4);
    playbackState->playbackScales = Mem_AllocByCategory(playbackState->playbackEntryCount << 4, 0);
    MI_CpuFill8(playbackState->playbackScales, 0, playbackState->playbackEntryCount << 4);
    playbackState->playbackDepthSortOffsets = Mem_AllocByCategory(playbackState->playbackEntryCount << 2, 0);
    MI_CpuFill8(playbackState->playbackDepthSortOffsets, 0, playbackState->playbackEntryCount << 2);
    playbackState->playbackTransformMatrices = Mem_AllocByCategory(playbackState->playbackEntryCount << 6, 0);
    MI_CpuFill8(playbackState->playbackTransformMatrices, 0, playbackState->playbackEntryCount << 6);
}
