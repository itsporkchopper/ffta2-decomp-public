#include "types.h"

// Keep the original string addresses within the contiguous storage.
// linker-alias: gFontUseMojiImagePath gFontUseMojiTablePath 0x1c .data
// linker-alias: gFontWidthTablePath gFontUseMojiTablePath 0x38 .data
// linker-alias: gFontPalettePath gFontUseMojiTablePath 0x58 .data

u8 gFontUseMojiTablePath[116] =
    "menu/font/UseMoji_table.bin" "\0"
    "menu/font/UseMoji_image.bin" "\0"
    "menu/font/FontWidthTable.bin" "\0\0\0\0"
    "menu/font/fontpalette.bin";
