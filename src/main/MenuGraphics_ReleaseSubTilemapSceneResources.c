#include "types.h"

extern void MenuGraphics_ReleaseSubBgPalette(void *, s32);
extern void MenuGraphics_ReleaseSubBgCharacters(void *, s32, s32);

extern void MenuGraphics_ReleaseSubObjPalette(void *, s32);
extern void MenuGraphics_ReleaseSprites(void *, s32);
extern void Mem_FreeThunk(void);

extern u8 gMenuGraphicsSubTilemapSceneBgPaletteResource[];
extern u8 gMenuGraphicsSubTilemapSceneBg0CharacterResource[];
extern u8 gMenuGraphicsSubTilemapSceneBg2CharacterResource[];
extern u8 gMenuGraphicsSubTilemapSceneObjPaletteResource[];
extern u8 gMenuGraphicsSubTilemapSceneSpriteResource[];

typedef struct {
    u32 pad0[1];
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
} G;
extern G gMenuGraphicsSubTilemapSceneControl;

typedef struct {
    u32 pad : 8;
    u32 f : 5;
} R;

typedef struct { u8 b[0x28]; } E;
extern E gMenuGraphicsSubBg0TilemapLoadPrefix[];

extern void MenuGraphics_ReleaseSubBgTilemap(void *, s32, s32);
#pragma opt_strength_reduction off
void MenuGraphics_ReleaseSubTilemapSceneResources(void)
{
    s32 i;
    MenuGraphics_ReleaseSubBgPalette(gMenuGraphicsSubTilemapSceneBgPaletteResource, 1);
    MenuGraphics_ReleaseSubBgCharacters(gMenuGraphicsSubTilemapSceneBg0CharacterResource, 0, 1);
    MenuGraphics_ReleaseSubBgCharacters(gMenuGraphicsSubTilemapSceneBg2CharacterResource, 2, 1);
    i = 0;
    goto cond;
body:
    MenuGraphics_ReleaseSubBgTilemap(&gMenuGraphicsSubBg0TilemapLoadPrefix[i], i, 1);
    i++;
cond:
    if (i < 4) goto body;
    MenuGraphics_ReleaseSubObjPalette(gMenuGraphicsSubTilemapSceneObjPaletteResource, 1);
    MenuGraphics_ReleaseSprites(gMenuGraphicsSubTilemapSceneSpriteResource, 1);
    ((R *)0x4001000)->f = 0x1f;
    gMenuGraphicsSubTilemapSceneControl.f10 = 1;
    gMenuGraphicsSubTilemapSceneControl.fc = 0;
    gMenuGraphicsSubTilemapSceneControl.f8 = 0;
    if (gMenuGraphicsSubTilemapSceneControl.f4 != 0) {
        Mem_FreeThunk();
        gMenuGraphicsSubTilemapSceneControl.f4 = 0;
    }
}
