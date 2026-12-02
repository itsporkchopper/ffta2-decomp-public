#ifndef MENU_GRAPHICS_SUB_SCREEN_MENU_CONTROL_H
#define MENU_GRAPHICS_SUB_SCREEN_MENU_CONTROL_H

#include "menu_graphics_resource.h"

typedef struct {
    u8 cachedCalendarDayIndex;
    u8 pad1[3];
    s32 layoutResetPending;
    s32 bg2ScrollYFx12;
    s32 taskReady;
    s32 updatesSuspended;
    s32 resourcesLoaded;
} MenuGraphicsSubScreenMenuControl;

extern MenuGraphicsSubScreenMenuControl gMenuGraphicsSubScreenMenuControl;

typedef struct {
    MenuGraphicsSpriteResource spriteLoad;
    MenuGraphicsPaletteResource objPaletteLoad;
    MenuGraphicsTilemapResource bg2TilemapLoad;
    MenuGraphicsTilemapResource bg0TilemapLoad;
    MenuGraphicsCharacterResource bg0CharacterLoad;
    MenuGraphicsPaletteResource bgPaletteLoad;
    s16 positionAndSpacing[0x68 / sizeof(s16)];
} MenuGraphicsSubScreenResourceStorage;
SYSTEM_DATA_ASSERT_SIZE(MenuGraphicsSubScreenResourceStorage, 0x14c);

extern MenuGraphicsSubScreenResourceStorage gMenuGraphicsSubScreenMenuSpriteResource;

#endif
