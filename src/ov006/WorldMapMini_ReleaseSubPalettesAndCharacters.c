#include "types.h"

extern u8 *data_ov006_02136200;
extern void MenuGraphics_ReleaseSubBgPalette(void *, s32);
extern void MenuGraphics_ReleaseSubBgCharacters(void *, s32, s32);
extern void MenuGraphics_ReleaseSubObjPalette(void *, s32);

void WorldMapMini_ReleaseSubPalettesAndCharacters(s32 a)
{
    MenuGraphics_ReleaseSubBgPalette(data_ov006_02136200 + 0x448, a);
    MenuGraphics_ReleaseSubBgCharacters(data_ov006_02136200 + 0x46c, 0, a);
    MenuGraphics_ReleaseSubObjPalette(data_ov006_02136200 + 0x558, a);
}
