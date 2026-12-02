#include "types.h"

typedef struct {
    u8 *entryColorCurves;
    u8 *playbackIndicesByColorEntry;
    u8 *playbackRotationCurves;
    u8 *playbackScaleCurves;
    u8 *playbackDepthSortCurves;
    u8 *playbackColorCurves;
    u8 *resourceKeysByPlaybackEntry;
    u8 *resourceCodes;
    u8 *spriteResources;
    u8 colorEntryCount;
    u8 playbackEntryCount;
} EfxAuxPlaybackResourceStateView;

extern void Mem_FreeAny(void *);
extern void EfxAux_ReleaseColorCurve(void *);
extern void EfxAux_ReleaseVectorCurve(void *);
extern void EfxAux_ReleaseScalarTrack(void *);
extern void EfxAux_FreePlaybackBuffers(void *);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void EfxAux_ClearResource(EfxAuxPlaybackResourceStateView *playbackState)
{
    s32 i;

    i = 0;
    goto c1;
b1:
    EfxAux_ReleaseColorCurve(playbackState->entryColorCurves + i * 0x44);
    i++;
c1:
    if (i < playbackState->colorEntryCount) goto b1;
    if (playbackState->entryColorCurves != 0) {
        Mem_FreeAny(playbackState->entryColorCurves);
        playbackState->entryColorCurves = 0;
    }
    if (playbackState->playbackIndicesByColorEntry != 0) {
        Mem_FreeAny(playbackState->playbackIndicesByColorEntry);
        playbackState->playbackIndicesByColorEntry = 0;
    }
    i = 0;
    goto c2;
b2:
    EfxAux_ReleaseVectorCurve(playbackState->playbackRotationCurves + i * 0x34);
    EfxAux_ReleaseVectorCurve(playbackState->playbackScaleCurves + i * 0x34);
    EfxAux_ReleaseScalarTrack(playbackState->playbackDepthSortCurves + i * 16);
    EfxAux_ReleaseColorCurve(playbackState->playbackColorCurves + i * 0x44);
    i++;
c2:
    if (i < playbackState->playbackEntryCount) goto b2;
    if (playbackState->playbackRotationCurves != 0) {
        Mem_FreeAny(playbackState->playbackRotationCurves);
        playbackState->playbackRotationCurves = 0;
    }
    if (playbackState->playbackScaleCurves != 0) {
        Mem_FreeAny(playbackState->playbackScaleCurves);
        playbackState->playbackScaleCurves = 0;
    }
    if (playbackState->playbackDepthSortCurves != 0) {
        Mem_FreeAny(playbackState->playbackDepthSortCurves);
        playbackState->playbackDepthSortCurves = 0;
    }
    if (playbackState->playbackColorCurves != 0) {
        Mem_FreeAny(playbackState->playbackColorCurves);
        playbackState->playbackColorCurves = 0;
    }
    if (playbackState->resourceKeysByPlaybackEntry != 0) {
        Mem_FreeAny(playbackState->resourceKeysByPlaybackEntry);
        playbackState->resourceKeysByPlaybackEntry = 0;
    }
    if (playbackState->resourceCodes != 0) {
        Mem_FreeAny(playbackState->resourceCodes);
        playbackState->resourceCodes = 0;
    }
    if (playbackState->spriteResources != 0) {
        Mem_FreeAny(playbackState->spriteResources);
        playbackState->spriteResources = 0;
    }
    EfxAux_FreePlaybackBuffers(playbackState);
}
