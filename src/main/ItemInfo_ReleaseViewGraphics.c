#include "types.h"

typedef struct { u8 pad[0xc]; u32 fc; u8 pad2[0x2c]; u32 f3c; } G6;
typedef struct { u32 w[10]; } W;

extern G6 gItemInfoState;
extern W gItemInfoBgPaletteLoad;
extern W gItemInfoBgCharacterLoad;
extern W gItemInfoBg0TilemapLoad;
extern W gItemInfoBg2TilemapLoad;
extern W gItemInfoSpriteLoad;
extern W gItemInfoSharedCharacterLoad;
extern W data_02132b08;
extern u32 gItemInfoStatTilemapPointers[];

extern void MenuGraphics_ReleaseSubBgPalette(void *p, u32 a);
extern void MenuGraphics_ReleaseSubBgCharacters(void *p, u32 a, u32 b);
extern void MenuGraphics_ReleaseSubBgTilemap(void *p, u32 a, u32 b);
extern void MenuGraphics_ReleaseSprites(void *p, u32 a);
extern void MenuGraphics_ReleaseSubObjPalette(void *p, u32 a);
extern void func_02086118(u32 a);
extern void ResourceHeap_Free(u32 a, u32 b);
extern void MenuGraphics_ResetSubDisplay(void);

#pragma opt_strength_reduction off
void ItemInfo_ReleaseViewGraphics(void)
{
    s32 i;
    u32 v;
    G6 *g = &gItemInfoState;
    g->f3c = 0;
    MenuGraphics_ReleaseSubBgPalette(&gItemInfoBgPaletteLoad, 0);
    MenuGraphics_ReleaseSubBgCharacters(&gItemInfoBgCharacterLoad, 0, 0);
    MenuGraphics_ReleaseSubBgTilemap(&gItemInfoBg0TilemapLoad, 0, 0);
    MenuGraphics_ReleaseSubBgTilemap(&gItemInfoBg2TilemapLoad, 2, 0);
    MenuGraphics_ReleaseSprites(&gItemInfoSpriteLoad, 0);
    MenuGraphics_ReleaseSubObjPalette(&data_02132b08, 0);
    MenuGraphics_ReleaseSubBgCharacters(&gItemInfoSharedCharacterLoad, 0, 0);
    func_02086118(g->fc);
    g->fc = 0;
    i = 0;
    goto c;
b:
    v = gItemInfoStatTilemapPointers[i];
    if (v != 0) {
        ResourceHeap_Free(4, v);
        gItemInfoStatTilemapPointers[i] = 0;
    }
    i++;
c:
    if (i < 0x15) goto b;
    MenuGraphics_ResetSubDisplay();
}
