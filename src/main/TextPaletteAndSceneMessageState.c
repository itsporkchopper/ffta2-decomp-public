#include "types.h"


typedef struct {
    s32 glyphPaletteAddress;
    s8 windowPaletteOverride;
    u8 reserved[3];
    u32 sharedUiMessageUnloadGate;
} TextPaletteAndSceneMessageState;

TextPaletteAndSceneMessageState gTextPaletteAndSharedMessageUnloadStateStorage = { -1, -1, { 0, 0, 0 }, 1 };
