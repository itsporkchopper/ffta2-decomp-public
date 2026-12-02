#include "types.h"

// linker-alias: gUiInlineGraphicPaletteIndexStorage gUiInlineGraphicRectIndices 28 .data
// The animated index can reach into the immediately following palette indices.
u8 gUiInlineGraphicRectIndices[56] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 0, 0, 10, 11,
    12, 13, 0, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1,
    1, 1, 1, 2, 3, 2, 3, 3, 2, 2, 2, 4, 4, 4,
};
