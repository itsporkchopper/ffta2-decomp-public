#ifndef FFTA2_OAM_SPRITE_H
#define FFTA2_OAM_SPRITE_H

#include "assert_size.h"
#include "types.h"

/* Decoded sprite part shared by the menu and effect OAM renderers. */
typedef struct OamSpritePart {
    s16 x;
    s16 y;
    u8 affineEnabled;
    u8 unk_05;
    u8 horizontalFlip;
    u8 verticalFlip;
    u8 doubleSizeOrDisable;
    u8 unk_09;
    u8 colorMode;
    u8 shape;
    u8 size;
    u8 paletteIndex;
    u16 baseAttribute2;
} OamSpritePart;
SYSTEM_DATA_ASSERT_SIZE(OamSpritePart, 0x10);

#endif
