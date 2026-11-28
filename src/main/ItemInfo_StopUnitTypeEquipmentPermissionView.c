#include "types.h"

extern struct { u8 pad[0x2c]; s32 shutdownRequested; u8 pad2[0xc]; s32 ready; } gItemInfoState;
extern u8 gItemInfoUnitTypeEquipmentPermissionPaletteLoad[], gItemInfoUnitTypeEquipmentPermissionCharacterLoad[], gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad[], gItemInfoUnitTypeEquipmentPermissionBg2TilemapLoad[];
extern void ItemInfo_ReleaseSharedGraphics(void);
extern void MenuGraphics_ReleaseSubBgPalette(void *, s32);
extern void MenuGraphics_ReleaseSubBgCharacters(void *, s32, s32);
extern void MenuGraphics_ReleaseSubBgTilemap(void *, s32, s32);
extern void MenuGraphics_ResetSubDisplay(void);

void ItemInfo_StopUnitTypeEquipmentPermissionView(void)
{
    ItemInfo_ReleaseSharedGraphics();
    MenuGraphics_ReleaseSubBgPalette(gItemInfoUnitTypeEquipmentPermissionPaletteLoad, 0);
    MenuGraphics_ReleaseSubBgCharacters(gItemInfoUnitTypeEquipmentPermissionCharacterLoad, 0, 0);
    MenuGraphics_ReleaseSubBgTilemap(gItemInfoUnitTypeEquipmentPermissionBg0TilemapLoad, 0, 0);
    MenuGraphics_ReleaseSubBgTilemap(gItemInfoUnitTypeEquipmentPermissionBg2TilemapLoad, 2, 0);
    MenuGraphics_ResetSubDisplay();
    gItemInfoState.shutdownRequested = 1;
    gItemInfoState.ready = 0;
}
