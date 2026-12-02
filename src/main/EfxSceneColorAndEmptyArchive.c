#include "types.h"

// linker-alias: gEfxAudioEmptyArchivePathSentinel gEfxSceneColorTransitionStep 0x4 .data

typedef struct {
    s32 colorTransitionStep;
    u8 emptyArchivePath[4];
} EfxSceneColorAndEmptyArchive;

EfxSceneColorAndEmptyArchive gEfxSceneColorTransitionStep = { 2, { 0 } };
