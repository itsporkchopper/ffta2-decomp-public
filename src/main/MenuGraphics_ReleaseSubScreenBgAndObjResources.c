#include "types.h"
typedef struct { u32 f0, f4, f8, fc, f10, f14; } G;
extern G gMenuGraphicsSubScreenMenuControl;
extern char gMenuGraphicsSubScreenMenuBgPaletteResource[], gMenuGraphicsSubScreenMenuBg0CharacterResource[], gMenuGraphicsSubScreenMenuBg0TilemapResource[], gMenuGraphicsSubScreenMenuBg2TilemapResource[], gMenuGraphicsSubScreenMenuObjPaletteResource[], gMenuGraphicsSubScreenMenuSpriteResource[];
extern void MenuGraphics_ReleaseSubBgPalette(void *, s32);
extern void MenuGraphics_ReleaseSubBgCharacters(void *, s32, s32);
extern void MenuGraphics_ReleaseSubBgTilemap(void *, s32, s32);
extern void MenuGraphics_ReleaseSubObjPalette(void *, s32);
extern void MenuGraphics_ReleaseSprites(void *, s32);
void MenuGraphics_ReleaseSubScreenBgAndObjResources(void)
{
    if (gMenuGraphicsSubScreenMenuControl.f14 == 0) return;
    MenuGraphics_ReleaseSubBgPalette(gMenuGraphicsSubScreenMenuBgPaletteResource, 0);
    MenuGraphics_ReleaseSubBgCharacters(gMenuGraphicsSubScreenMenuBg0CharacterResource, 0, 0);
    MenuGraphics_ReleaseSubBgTilemap(gMenuGraphicsSubScreenMenuBg0TilemapResource, 0, 0);
    MenuGraphics_ReleaseSubBgTilemap(gMenuGraphicsSubScreenMenuBg2TilemapResource, 2, 0);
    MenuGraphics_ReleaseSubObjPalette(gMenuGraphicsSubScreenMenuObjPaletteResource, 0);
    MenuGraphics_ReleaseSprites(gMenuGraphicsSubScreenMenuSpriteResource, 0);
    gMenuGraphicsSubScreenMenuControl.f14 = 0;
}
