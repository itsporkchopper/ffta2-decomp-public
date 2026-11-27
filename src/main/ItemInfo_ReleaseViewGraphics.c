#include "types.h"

typedef struct { u8 pad[0xc]; u32 sharedGraphicsData; u8 pad2[0x2c]; u32 viewGraphicsActive; } ItemInfoGraphicsStateAccess;
typedef struct { u32 w[10]; } GraphicsLoadWordsAccess;

extern ItemInfoGraphicsStateAccess gItemInfoState;
extern GraphicsLoadWordsAccess gItemInfoBgPaletteLoad;
extern GraphicsLoadWordsAccess gItemInfoBgCharacterLoad;
extern GraphicsLoadWordsAccess gItemInfoBg0TilemapLoad;
extern GraphicsLoadWordsAccess gItemInfoBg2TilemapLoad;
extern GraphicsLoadWordsAccess gItemInfoSpriteLoad;
extern GraphicsLoadWordsAccess gItemInfoSharedCharacterLoad;
extern GraphicsLoadWordsAccess gItemInfoSharedObjPaletteLoad;
extern u32 gItemInfoStatTilemapPointers[];

extern void MenuGraphics_ReleaseSubBgPalette(void *p, u32 a);
extern void MenuGraphics_ReleaseSubBgCharacters(void *p, u32 a, u32 b);
extern void MenuGraphics_ReleaseSubBgTilemap(void *p, u32 a, u32 b);
extern void MenuGraphics_ReleaseSprites(void *p, u32 a);
extern void MenuGraphics_ReleaseSubObjPalette(void *p, u32 a);
extern void MenuGraphics_ReleaseCharacterStagingBuffer(u32 a);
extern void ResourceHeap_Free(u32 a, u32 b);
extern void MenuGraphics_ResetSubDisplay(void);

#pragma opt_strength_reduction off
void ItemInfo_ReleaseViewGraphics(void)
{
    s32 i;
    u32 statTilemapData;
    ItemInfoGraphicsStateAccess *state = &gItemInfoState;
    state->viewGraphicsActive = 0;
    MenuGraphics_ReleaseSubBgPalette(&gItemInfoBgPaletteLoad, 0);
    MenuGraphics_ReleaseSubBgCharacters(&gItemInfoBgCharacterLoad, 0, 0);
    MenuGraphics_ReleaseSubBgTilemap(&gItemInfoBg0TilemapLoad, 0, 0);
    MenuGraphics_ReleaseSubBgTilemap(&gItemInfoBg2TilemapLoad, 2, 0);
    MenuGraphics_ReleaseSprites(&gItemInfoSpriteLoad, 0);
    MenuGraphics_ReleaseSubObjPalette(&gItemInfoSharedObjPaletteLoad, 0);
    MenuGraphics_ReleaseSubBgCharacters(&gItemInfoSharedCharacterLoad, 0, 0);
    MenuGraphics_ReleaseCharacterStagingBuffer(state->sharedGraphicsData);
    state->sharedGraphicsData = 0;
    i = 0;
    goto c;
b:
    statTilemapData = gItemInfoStatTilemapPointers[i];
    if (statTilemapData != 0) {
        ResourceHeap_Free(4, statTilemapData);
        gItemInfoStatTilemapPointers[i] = 0;
    }
    i++;
c:
    if (i < 0x15) goto b;
    MenuGraphics_ResetSubDisplay();
}
