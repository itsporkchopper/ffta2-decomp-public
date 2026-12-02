#include "types.h"

// linker-alias: gMenuGraphicsFirstSubTilemapSectionStartIndex gMenuGraphicsSubPaletteAnimationStateStorage 0x6 .data
// linker-alias: gMenuGraphicsFirstSubTilemapSectionWidth gMenuGraphicsSubPaletteAnimationStateStorage 0x8 .data
// linker-alias: gMenuGraphicsFirstSubTilemapSectionHeight gMenuGraphicsSubPaletteAnimationStateStorage 0xa .data

typedef struct {
    u32 paletteAnimationPosition;
    s8 paletteAnimationStep;
    u8 paletteAnimationReserved;
    u16 firstSectionStartIndex;
    u16 firstSectionWidth;
    u16 firstSectionHeight;
} MenuGraphicsSubPaletteAndFirstTilemapSection;

MenuGraphicsSubPaletteAndFirstTilemapSection gMenuGraphicsSubPaletteAnimationStateStorage = {
    28, -1, 0, 72, 9, 2,
};
