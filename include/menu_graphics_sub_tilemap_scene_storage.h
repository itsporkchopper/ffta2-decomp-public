#ifndef MENU_GRAPHICS_SUB_TILEMAP_SCENE_STORAGE_H
#define MENU_GRAPHICS_SUB_TILEMAP_SCENE_STORAGE_H

#include "menu_graphics_resource.h"

typedef struct {
    s32 paletteCycleCountdown;
    u16 *animatedPaletteData;
    u32 resourcesReady;
    u32 taskStarted;
    u32 stopRequested;
    u8 paletteCycleUploadBuffer[0x1e];
    u8 paletteLowerBoundVisitCount;
    u8 spriteAnimationTick;
    u32 paletteUpdateCount;
} MenuGraphicsSubTilemapSceneStorage;

extern MenuGraphicsSubTilemapSceneStorage gMenuGraphicsSubTilemapSceneControl;
extern u8 gMenuGraphicsSubBgPaletteCycleUploadBuffer[0x1e];
typedef struct {
    s32 loadComplete;
    u16 paletteCycleColors[30];
} MenuGraphicsSubTilemapPaletteCycleStorage;

extern MenuGraphicsSubTilemapPaletteCycleStorage gMenuGraphicsSubTilemapLoadComplete;
extern u16 gMenuGraphicsSubBgPaletteCycleColors[30];
extern u16 gMenuGraphicsSubBgPaletteCycleRepeatColors[15];

typedef struct {
    MenuGraphicsSpriteResource spriteLoad;
    MenuGraphicsPaletteResource objPaletteLoad;
    MenuGraphicsTilemapResource bgTilemapLoads[4];
    MenuGraphicsCharacterResource bg2CharacterLoad;
    MenuGraphicsCharacterResource bg0CharacterLoad;
    MenuGraphicsPaletteResource animatedPaletteLoad;
    MenuGraphicsPaletteResource bgPaletteLoad;
} MenuGraphicsSubTilemapSceneResourceStorage;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsSubTilemapSceneResourceStorage, 0x17c);

extern MenuGraphicsSubTilemapSceneResourceStorage gMenuGraphicsSubTilemapSceneSpriteResource;

#endif
