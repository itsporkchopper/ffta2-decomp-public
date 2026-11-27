#include "types.h"

extern struct { u8 pad[0x2c]; s32 f2c; u8 pad2[0xc]; s32 f3c; } gItemInfoState;
extern u8 data_02132778[], data_02132754[], data_02132704[], data_0213272c[];
extern void ItemInfo_ReleaseSharedGraphics(void);
extern void MenuGraphics_ReleaseSubBgPalette(void *, s32);
extern void MenuGraphics_ReleaseSubBgCharacters(void *, s32, s32);
extern void MenuGraphics_ReleaseSubBgTilemap(void *, s32, s32);
extern void MenuGraphics_ResetSubDisplay(void);

void ItemInfo_StopUnitTypeEquipmentPermissionView(void)
{
    ItemInfo_ReleaseSharedGraphics();
    MenuGraphics_ReleaseSubBgPalette(data_02132778, 0);
    MenuGraphics_ReleaseSubBgCharacters(data_02132754, 0, 0);
    MenuGraphics_ReleaseSubBgTilemap(data_02132704, 0, 0);
    MenuGraphics_ReleaseSubBgTilemap(data_0213272c, 2, 0);
    MenuGraphics_ResetSubDisplay();
    gItemInfoState.f2c = 1;
    gItemInfoState.f3c = 0;
}
