#ifndef FFTA2_MENU_GRAPHICS_SHARED_SUB_RESOURCES_H
#define FFTA2_MENU_GRAPHICS_SHARED_SUB_RESOURCES_H

#include "menu_graphics_resource.h"

/* Shared sub-display resource storage, in linker order. */
typedef struct {
    MenuGraphicsSpriteResource subObjResource8Load;
    MenuGraphicsSpriteResource subObjResource5Load;
    MenuGraphicsPaletteResource subObjPaletteResource7;
    MenuGraphicsPaletteResource unitStripObjPaletteLoad;
    MenuGraphicsCharacterResource digitCharacterLoad;
    MenuGraphicsTilemapResource bg0TilemapResource6Load;
    MenuGraphicsTilemapResource tilemapTemplateLoad;
    MenuGraphicsTilemapResource bg0TilemapLoad;
    MenuGraphicsCharacterResource bg0CharacterLoad;
    MenuGraphicsPaletteResource bgPaletteLoad;
} MenuGraphicsSharedSubResourceStorage;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsSharedSubResourceStorage, 0x17c);

/* The linker names the block for its first sprite resource. */
extern MenuGraphicsSharedSubResourceStorage gMenuGraphicsSharedSubObjResource8LoadPrefix;
extern u32 gMenuGraphicsSharedSubObjResource8LoadTail;
extern MenuGraphicsSpriteResource gMenuGraphicsSharedSubObjResource5LoadPrefix;
extern u32 gMenuGraphicsSharedSubObjResource5LoadTail;
extern MenuGraphicsPaletteResource gMenuGraphicsSharedSubObjPaletteResource7;
extern MenuGraphicsPaletteResource gMenuGraphicsUnitStripObjPaletteResource;
extern MenuGraphicsCharacterResource gMenuGraphicsSubDigitCharacterResource;
extern MenuGraphicsTilemapResource gMenuGraphicsSharedSubBg0TilemapResource6;
extern MenuGraphicsTilemapResource gMenuGraphicsTilemapTemplateLoadState;
extern MenuGraphicsTilemapResource gMenuGraphicsSharedSubBg0TilemapResource;
extern MenuGraphicsCharacterResource gMenuGraphicsSharedSubBg0CharacterResource;
extern MenuGraphicsPaletteResource gMenuGraphicsSharedSubBgPaletteResource;

#endif
