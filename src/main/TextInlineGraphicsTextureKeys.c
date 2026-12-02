#include "types.h"

// linker-alias: gTextInlineGraphicsReleaseTextureName gTextInlineGraphicsLoadTextureName 0x8 .data
// linker-alias: gUiInlineGraphicDrawTextureKeyStorage gTextInlineGraphicsLoadTextureName 0x10 .data
// linker-alias: gUiInlineGraphicWidthTextureKeyStorage gTextInlineGraphicsLoadTextureName 0x18 .data

u8 gTextInlineGraphicsLoadTextureName[32] =
    "com_key" "\0"
    "com_key" "\0"
    "com_key" "\0"
    "com_key";
