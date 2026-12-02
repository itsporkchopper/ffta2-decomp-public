#ifndef FFTA2_WORLD_MAP_MINI_GRAPHICS_H
#define FFTA2_WORLD_MAP_MINI_GRAPHICS_H

#include "menu_graphics_resource.h"

/* The resource records at +0x448 in the mini world map state. */
typedef struct WorldMapMiniGraphicsResources {
    MenuGraphicsPaletteResource bgPalette;        /* state +0x448, archive entry 0x50 */
    MenuGraphicsCharacterResource bgCharacters;    /* state +0x46c, archive entry 0x4f */
    MenuGraphicsTilemapResource bg0Tilemap;         /* state +0x490, archive entry 0x54 */
    MenuGraphicsTilemapResource bg2DetailTilemap;   /* state +0x4b8, archive entry 0x55 */
    MenuGraphicsTilemapResource bg2ValueTilemap;    /* state +0x4e0, archive entry 0x56 */
    MenuGraphicsTilemapResource bg0TilemapEntry53;  /* state +0x508, archive entry 0x53 */
    MenuGraphicsSpriteResource objSprites;         /* state +0x530, archive entry 0x52 */
    MenuGraphicsPaletteResource objPalette;        /* state +0x558, archive entry 0x51 */
} WorldMapMiniGraphicsResources;
SYSTEM_DATA_ASSERT_SIZE(WorldMapMiniGraphicsResources, 0x134);

#endif
