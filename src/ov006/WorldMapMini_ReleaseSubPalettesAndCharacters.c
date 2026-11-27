#include "types.h"

extern u8 *gWorldMapMiniRuntimeState;
extern void MenuGraphics_ReleaseSubBgPalette(void *, s32);
extern void MenuGraphics_ReleaseSubBgCharacters(void *, s32, s32);
extern void MenuGraphics_ReleaseSubObjPalette(void *, s32);

void WorldMapMini_ReleaseSubPalettesAndCharacters(s32 a)
{
    MenuGraphics_ReleaseSubBgPalette(gWorldMapMiniRuntimeState + 0x448, a);
    MenuGraphics_ReleaseSubBgCharacters(gWorldMapMiniRuntimeState + 0x46c, 0, a);
    MenuGraphics_ReleaseSubObjPalette(gWorldMapMiniRuntimeState + 0x558, a);
}
