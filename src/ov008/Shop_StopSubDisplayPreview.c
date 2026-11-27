#include "types.h"

typedef struct {
    u8 pad[8];
    u32 f8;
    u32 fc;
} G;

typedef struct {
    u8 pad[0x44];
    u32 f44;
} H;

extern G gShop;
extern H gShopRecipePreviewSelection;
extern u8 gShopSubDisplayBgPaletteLoad[];
extern u8 gShopSubDisplayBgCharacterLoad[];
extern u8 gShopSubDisplayBgTilemapLoad[];
extern u8 gShopSubDisplayObjPaletteLoad[];
extern u8 gShopSubDisplaySpriteLoad[];
extern u32 gShopPreviewGroupLabelObjectIds[];

extern void MenuGraphics_ReleaseSubBgPalette(void *p, u32 a);
extern void MenuGraphics_ReleaseSubBgCharacters(void *p, u32 a, u32 b);
extern void MenuGraphics_ReleaseSubBgTilemap(void *p, u32 a, u32 b);
extern void MenuGraphics_ReleaseSubObjPalette(void *p, u32 a);
extern void MenuGraphics_ReleaseSprites(void *p, u32 a);
extern void Mem_FreeAny(u32 a);
extern void Shop_ReleaseSubBgIconSlots(void);
extern void Obj_DestroyById(void *p);

#pragma opt_strength_reduction off
void Shop_StopSubDisplayPreview(void)
{
    s32 i;
    gShop.f8 = 1;
    gShop.fc = 0;
    MenuGraphics_ReleaseSubBgPalette(gShopSubDisplayBgPaletteLoad, 1);
    MenuGraphics_ReleaseSubBgCharacters(gShopSubDisplayBgCharacterLoad, 0, 1);
    MenuGraphics_ReleaseSubBgTilemap(gShopSubDisplayBgTilemapLoad, 0, 1);
    MenuGraphics_ReleaseSubObjPalette(gShopSubDisplayObjPaletteLoad, 1);
    MenuGraphics_ReleaseSprites(gShopSubDisplaySpriteLoad, 1);
    Mem_FreeAny(gShopRecipePreviewSelection.f44);
    Shop_ReleaseSubBgIconSlots();
    i = 0;
    goto c;
b:
    Obj_DestroyById(&gShopPreviewGroupLabelObjectIds[i]);
    i++;
c:
    if (i < 7) goto b;
}
#pragma opt_strength_reduction reset
