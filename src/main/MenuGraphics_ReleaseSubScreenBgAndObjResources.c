#include "types.h"
typedef struct { u32 f0, f4, f8, fc, f10, f14; } G;
extern G gMenuGraphicsSubScreenMenuControl;
extern char data_02131a7c[], data_02131a58[], data_02131a30[], data_02131a08[], data_021319e4[], gMenuGraphicsSubScreenMenuSpriteResource[];
extern void MenuGraphics_ReleaseSubBgPalette(void *, s32);
extern void MenuGraphics_ReleaseSubBgCharacters(void *, s32, s32);
extern void MenuGraphics_ReleaseSubBgTilemap(void *, s32, s32);
extern void MenuGraphics_ReleaseSubObjPalette(void *, s32);
extern void MenuGraphics_ReleaseSprites(void *, s32);
void MenuGraphics_ReleaseSubScreenBgAndObjResources(void)
{
    if (gMenuGraphicsSubScreenMenuControl.f14 == 0) return;
    MenuGraphics_ReleaseSubBgPalette(data_02131a7c, 0);
    MenuGraphics_ReleaseSubBgCharacters(data_02131a58, 0, 0);
    MenuGraphics_ReleaseSubBgTilemap(data_02131a30, 0, 0);
    MenuGraphics_ReleaseSubBgTilemap(data_02131a08, 2, 0);
    MenuGraphics_ReleaseSubObjPalette(data_021319e4, 0);
    MenuGraphics_ReleaseSprites(gMenuGraphicsSubScreenMenuSpriteResource, 0);
    gMenuGraphicsSubScreenMenuControl.f14 = 0;
}
