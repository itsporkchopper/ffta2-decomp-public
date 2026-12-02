#include "types.h"

typedef struct {
    u8 pad0[0x28];
    u32 evaluationIndex;
    void *modulatedColors;
    void *playbackRotations;
    void *playbackScales;
    void *playbackDepthSortOffsets;
    void *playbackTransformMatrices;
} EfxAuxPlaybackResourceStateView;

extern void Mem_FreeAny(void *);

void EfxAux_FreePlaybackBuffers(EfxAuxPlaybackResourceStateView *playbackState)
{
    playbackState->evaluationIndex = 0;
    if (playbackState->modulatedColors != 0) {
        Mem_FreeAny(playbackState->modulatedColors);
        playbackState->modulatedColors = 0;
    }
    if (playbackState->playbackRotations != 0) {
        Mem_FreeAny(playbackState->playbackRotations);
        playbackState->playbackRotations = 0;
    }
    if (playbackState->playbackScales != 0) {
        Mem_FreeAny(playbackState->playbackScales);
        playbackState->playbackScales = 0;
    }
    if (playbackState->playbackDepthSortOffsets != 0) {
        Mem_FreeAny(playbackState->playbackDepthSortOffsets);
        playbackState->playbackDepthSortOffsets = 0;
    }
    if (playbackState->playbackTransformMatrices != 0) {
        Mem_FreeAny(playbackState->playbackTransformMatrices);
        playbackState->playbackTransformMatrices = 0;
    }
}
