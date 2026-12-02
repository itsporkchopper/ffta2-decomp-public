#include "types.h"

// linker-alias: gMenuGraphicsCornerBlendAlphaFx12 gMenuGraphicsPreSwapSpriteGroupsEnabled 0x4 .data
// linker-alias: gMenuGraphicsCornerBlendAlphaStepFx12 gMenuGraphicsPreSwapSpriteGroupsEnabled 0x8 .data
// linker-alias: gMenuGraphicsShutdownFadeCheckPending gMenuGraphicsPreSwapSpriteGroupsEnabled 0xc .data
// linker-alias: gMenuGraphicsSubTilemapRestartNeedsShutdown gMenuGraphicsPreSwapSpriteGroupsEnabled 0x10 .data
// linker-alias: gMenuGraphicsRedundantUnitSelectionCheckEnabled gMenuGraphicsPreSwapSpriteGroupsEnabled 0x14 .data
// linker-alias: gMenuGraphicsUnitPreloadInitializationRequired gMenuGraphicsPreSwapSpriteGroupsEnabled 0x18 .data

typedef struct {
    s32 preSwapSpriteGroupsEnabled;
    fx32 cornerBlendAlpha;
    fx32 cornerBlendAlphaStep;
    s32 shutdownFadeCheckPending;
    s32 subTilemapRestartNeedsShutdown;
    s32 redundantUnitSelectionCheckEnabled;
    s32 unitPreloadInitializationRequired;
} MenuGraphicsSubDisplayTransitionTail;

MenuGraphicsSubDisplayTransitionTail gMenuGraphicsPreSwapSpriteGroupsEnabled = {
    1, 4096, 6553, 1, 1, 1, 1,
};
