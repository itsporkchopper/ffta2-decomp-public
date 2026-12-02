#include "menu_graphics_resource.h"

typedef struct { u8 f0, f1; u8 pad_a[2]; u16 h4; u8 pad_b[2]; u32 f8; u32 sharedGraphicsData; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; u32 f28; u32 f2c; u32 f30; u32 f34; u32 f38; u8 pad_c[0x5a]; u16 h96; u8 pad_d[4]; u32 sharedGraphicsActive; } ItemInfoSharedGraphicsAccess;
extern ItemInfoSharedGraphicsAccess gItemInfoState;
extern MenuGraphicsCharacterResource gItemInfoSharedCharacterLoad;
extern MenuGraphicsPaletteResource gItemInfoSharedObjPaletteLoad;
extern void MenuGraphics_ReleaseSubObjPalette(MenuGraphicsPaletteResource *palette, s32 clearPalette);
extern void MenuGraphics_ReleaseSubBgCharacters(MenuGraphicsCharacterResource *characters, u32 bgIndex, s32 clearVram);
extern void MenuGraphics_ReleaseCharacterStagingBuffer(u32 stagingBufferAddress);

void ItemInfo_ReleaseSharedGraphics(void)
{
    ItemInfoSharedGraphicsAccess *state = &gItemInfoState;
    if (state->sharedGraphicsActive == 0) return;
    state->sharedGraphicsActive = 0;
    MenuGraphics_ReleaseSubObjPalette(&gItemInfoSharedObjPaletteLoad, 0);
    MenuGraphics_ReleaseSubBgCharacters(&gItemInfoSharedCharacterLoad, 0, 0);
    MenuGraphics_ReleaseCharacterStagingBuffer(gItemInfoState.sharedGraphicsData);
    gItemInfoState.sharedGraphicsData = 0;
}
