#include "types.h"


typedef struct {
    s32 scenePlaybackEnabled;
    u8 auxiliaryAlpha[2];
    u8 reserved[2];
} EfxScenePlaybackGateAndAuxAlpha;

EfxScenePlaybackGateAndAuxAlpha gEfxScenePlaybackGateAndAuxAlphaStorage = { 1, { 16, 16 }, { 0, 0 } };
