#ifndef FFTA2_OBJ_TILE_TEXT_H
#define FFTA2_OBJ_TILE_TEXT_H

#include "assert_size.h"
#include "types.h"

typedef struct ObjTileTextCreateInfo {
    s16 positionX;
    s16 positionY;
    u16 width;
    u8 height;
    u8 unk_07;
    u8 *encodedText;
    u8 glyphAdvanceReduction;
    u8 unused_0d;
    u8 unk_0e[2];
    u32 fontPaletteEntryIndex;
    u32 textMetadata;
    u32 bgIndex;
    u16 messageId;
    u8 unk_1e[2];
    u8 *suppliedTileGraphics;
    u32 centerHorizontally : 1;
} ObjTileTextCreateInfo;
SYSTEM_DATA_ASSERT_SIZE(ObjTileTextCreateInfo, 0x28);

u32 Obj_CreateTileText(ObjTileTextCreateInfo *parameters);

#endif
