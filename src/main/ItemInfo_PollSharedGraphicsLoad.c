#include "menu_graphics_resource.h"

extern struct { u8 f0, f1; u8 pad_a[2]; u16 h4; u8 pad_b[2]; u32 f8; u32 sharedGraphicsData; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; u32 f24; u32 f28; u32 f2c; u32 f30; u32 f34; u32 f38; u8 pad_c[0x5a]; u16 h96; u8 pad_d[4]; u32 sharedGraphicsActive; } gItemInfoState;
extern MenuGraphicsCharacterResource gItemInfoSharedCharacterLoad;
extern MenuGraphicsPaletteResource gItemInfoSharedObjPaletteLoad;
extern s32 MenuGraphics_FinishResourceLoad(MenuGraphicsPaletteResource *resourceLoad);
extern s32 MenuGraphics_FinishCharacterLoad(MenuGraphicsCharacterResource *characterLoad);

s32 ItemInfo_PollSharedGraphicsLoad(void)
{
    if (gItemInfoState.sharedGraphicsActive == 0) {
        return 1;
    }
    if (MenuGraphics_FinishResourceLoad(&gItemInfoSharedObjPaletteLoad) != 0) {
        if (MenuGraphics_FinishCharacterLoad(&gItemInfoSharedCharacterLoad) != 0) {
            gItemInfoState.sharedGraphicsData = (u32)gItemInfoSharedCharacterLoad.characterData;
            gItemInfoSharedCharacterLoad.characterData = 0;
            return 1;
        }
    }
    return 0;
}
