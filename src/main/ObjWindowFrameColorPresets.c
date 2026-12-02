#include "types.h"

// linker-alias: gObjFirstWindowFramePresetGreen gObjFirstWindowFramePresetRed 0x1 .data
// linker-alias: gObjFirstWindowFramePresetBlue gObjFirstWindowFramePresetRed 0x2 .data
// linker-alias: gObjFirstWindowFramePresetAlpha gObjFirstWindowFramePresetRed 0x3 .data
// linker-alias: gObjSecondWindowFramePresetRgba gObjFirstWindowFramePresetRed 0x4 .data

typedef struct {
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
} ObjWindowFrameColorPreset;

ObjWindowFrameColorPreset gObjFirstWindowFramePresetRed[2] = {
    { 1, 2, 5, 19 },
    { 31, 16, 5, 19 },
};
