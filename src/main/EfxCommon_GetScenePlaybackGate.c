#include "types.h"

extern s32 gEfxScenePlaybackGateAndAuxAlphaStorage;

s32 EfxCommon_GetScenePlaybackGate(void)
{
    return gEfxScenePlaybackGateAndAuxAlphaStorage;
}
