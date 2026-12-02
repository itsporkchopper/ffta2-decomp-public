#ifndef FFTA2_ITEM_INFO_VIEW_RESOURCES_H
#define FFTA2_ITEM_INFO_VIEW_RESOURCES_H

#include "menu_graphics_resource.h"

/* Contiguous BSS for the item-info detail and equipment-permission views. */
typedef struct {
    MenuGraphicsTilemapResource equipmentPermissionTilemapLoads[2];
    MenuGraphicsCharacterResource equipmentPermissionCharacterLoad;
    MenuGraphicsPaletteResource equipmentPermissionPaletteLoad;
    MenuGraphicsTilemapResource statTilemapLoads[20];
    MenuGraphicsCharacterResource sharedCharacterLoad;
    MenuGraphicsSpriteResource spriteLoad;
    MenuGraphicsPaletteResource sharedObjPaletteLoad;
    MenuGraphicsTilemapResource bgTilemapLoads[2];
    MenuGraphicsCharacterResource bgCharacterLoad;
    MenuGraphicsPaletteResource bgPaletteLoad;
} ItemInfoViewResourceStorage;
SYSTEM_DATA_ASSERT_SIZE(ItemInfoViewResourceStorage, 0x4c0);

/* The linker names the block for its first tilemap record. */
extern ItemInfoViewResourceStorage gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad;

#endif
