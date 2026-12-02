#include "types.h"

// linker-alias: gItemMenuHelpLayoutLoadKeyStorage gItemMenuListLayoutLoadKeyStorage 0xc .data
// linker-alias: gItemMenuQuantitySelectorIconTextureKeyStorage gItemMenuListLayoutLoadKeyStorage 0x14 .data
// linker-alias: gItemSelectWindowLayoutLoadKeyStorage gItemMenuListLayoutLoadKeyStorage 0x20 .data
// linker-alias: gItemSelectWindowLayoutPayloadKeyStorage gItemMenuListLayoutLoadKeyStorage 0x2c .data

u8 gItemMenuListLayoutLoadKeyStorage[56] =
    "shop_menu" "\0\0\0"
    "help" "\0\0\0\0"
    "item_icons" "\0\0"
    "shop_menu" "\0\0\0"
    "shop_menu";
