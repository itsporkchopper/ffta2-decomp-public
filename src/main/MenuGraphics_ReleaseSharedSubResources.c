#include "types.h"
typedef struct { u32 pad[6]; s32 f18; s32 f1c; } S24;
extern u8 gMenuGraphicsSharedSubBgPaletteResource[], gMenuGraphicsSharedSubBg0CharacterResource[], gMenuGraphicsSharedSubBg0TilemapResource[], gMenuGraphicsTilemapTemplateLoadState[], gMenuGraphicsSharedSubBg0TilemapResource6[];
extern S24 gMenuGraphicsSubDigitCharacterResource;
extern u8 gMenuGraphicsUnitStripObjPaletteResource[], gMenuGraphicsSharedSubObjPaletteResource7[], gMenuGraphicsSharedSubObjResource5LoadPrefix[], gMenuGraphicsSharedSubObjResource8LoadPrefix[];
extern void MenuGraphics_ReleaseSubBgPalette(void *, s32);
extern void MenuGraphics_ReleaseSubBgCharacters(void *, s32, s32);
extern void MenuGraphics_ReleaseSubBgTilemap(void *, s32, s32);
extern void SubBgChar_FreeTiles(s32, u32);
extern void Mem_FreeThunk(s32);
extern void MenuGraphics_ReleaseSubObjPalette(void *, s32);
extern void MenuGraphics_ReleaseSprites(void *, s32);
extern void MenuGraphics_ClearSubResourcePositionLoad(void);
void MenuGraphics_ReleaseSharedSubResources(void)
{
    s32 v;
    MenuGraphics_ReleaseSubBgPalette(gMenuGraphicsSharedSubBgPaletteResource, 1);
    MenuGraphics_ReleaseSubBgCharacters(gMenuGraphicsSharedSubBg0CharacterResource, 0, 1);
    MenuGraphics_ReleaseSubBgTilemap(gMenuGraphicsSharedSubBg0TilemapResource, 0, 1);
    MenuGraphics_ReleaseSubBgTilemap(gMenuGraphicsTilemapTemplateLoadState, 0, 1);
    MenuGraphics_ReleaseSubBgTilemap(gMenuGraphicsSharedSubBg0TilemapResource6, 0, 1);
    v = gMenuGraphicsSubDigitCharacterResource.f1c;
    if (v != -1) {
        SubBgChar_FreeTiles(1, (u16)v);
        gMenuGraphicsSubDigitCharacterResource.f1c = -1;
    }
    if (gMenuGraphicsSubDigitCharacterResource.f18 != 0) {
        Mem_FreeThunk(gMenuGraphicsSubDigitCharacterResource.f18);
        gMenuGraphicsSubDigitCharacterResource.f18 = 0;
    }
    MenuGraphics_ReleaseSubObjPalette(gMenuGraphicsUnitStripObjPaletteResource, 1);
    MenuGraphics_ReleaseSubObjPalette(gMenuGraphicsSharedSubObjPaletteResource7, 1);
    MenuGraphics_ReleaseSprites(gMenuGraphicsSharedSubObjResource5LoadPrefix, 1);
    MenuGraphics_ReleaseSprites(gMenuGraphicsSharedSubObjResource8LoadPrefix, 1);
    MenuGraphics_ClearSubResourcePositionLoad();
}
