#include "types.h"

typedef struct {
    u32 pad[3];
    void (*cb)(u32);
} P;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
} G;

typedef struct {
    u8 pad[0x44];
    u32 f44;
    u8 pad2[0x4d - 0x48];
    u8 flag0 : 1;
} S;

extern G gShop;
extern S gShopRecipePreviewSelection;
extern u32 gShopSubDisplayBgPaletteLoad[];
extern u32 gShopSubDisplayBgCharacterLoad[];
extern u32 gShopSubDisplayBgTilemapLoad[];
extern u32 gShopSubDisplayObjPaletteLoad[];
extern u32 gShopSubDisplaySpriteLoad[];
extern u8 gShopPreviewGroupLabelRightX[];

extern void MenuGraphics_ResetSubDisplay(void);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MenuGraphics_BeginResourceLoad(void *p, u32 a, u32 b);
extern u32 MenuGraphics_FinishResourceLoad(void *p);
extern u32 MenuGraphics_FinishCharacterLoad(void *p);
extern u32 MenuGraphics_FinishTilemapLoad(void *p);
extern u32 MenuGraphics_FinishSpriteLoad(void *p);
extern u32 Mem_AllocByCategory(u32 a, u32 b);
extern void MI_CpuCopy8(u32 dst, u32 src, u32 n);
extern void MenuGraphics_UploadSubBgPalette(void *p);
extern void MenuGraphics_UploadSubBgCharacters(void *p, u32 a);
extern void MenuGraphics_UploadSubBgTilemap(void *p, u32 a);
extern void MenuGraphics_UploadSubObjPalette(void *p);
extern void MenuGraphics_UploadSubObjTextures(void *p);
extern void Shop_AllocateSubBgIconSlots(void);
extern void MenuGraphics_LoadSubResourcePositions(P *p, u32 a, void *b);
extern void Shop_UpdateSubDisplayPreviewScroll(void);
extern void Shop_DrawSubDisplayPreviewSprites(void);
extern void Shop_UpdatePreviewIngredientGroupLabels(void);

void Shop_RunSubDisplayPreviewTask(P *p)
{
    u32 t;
    gShop.f8 = 0;
    gShop.fc = 0;
    MenuGraphics_ResetSubDisplay();
    MI_CpuFill8(gShopSubDisplayBgPaletteLoad, 0, 0x24);
    gShopSubDisplayBgPaletteLoad[6] = -1;
    gShopSubDisplayBgPaletteLoad[7] = 5;
    MI_CpuFill8(gShopSubDisplayBgCharacterLoad, 0, 0x24);
    gShopSubDisplayBgCharacterLoad[7] = -1;
    MI_CpuFill8(gShopSubDisplayBgTilemapLoad, 0, 0x28);
    gShopSubDisplayBgTilemapLoad[7] = -1;
    gShopSubDisplayBgTilemapLoad[8] = 5;
    MI_CpuFill8(gShopSubDisplayObjPaletteLoad, 0, 0x24);
    gShopSubDisplayObjPaletteLoad[6] = -1;
    gShopSubDisplayObjPaletteLoad[7] = 5;
    MI_CpuFill8(gShopSubDisplaySpriteLoad, 0, 0x28);
    gShopSubDisplaySpriteLoad[7] = -1;
    gShopSubDisplaySpriteLoad[8] = 5;
    MenuGraphics_BeginResourceLoad(gShopSubDisplayBgPaletteLoad, 0x45, 2);
    MenuGraphics_BeginResourceLoad(gShopSubDisplayBgCharacterLoad, 0x46, 2);
    MenuGraphics_BeginResourceLoad(gShopSubDisplayBgTilemapLoad, 0x47, 2);
    MenuGraphics_BeginResourceLoad(gShopSubDisplayObjPaletteLoad, 0x48, 2);
    MenuGraphics_BeginResourceLoad(gShopSubDisplaySpriteLoad, 0x49, 2);
    for (;;) {
        if (MenuGraphics_FinishResourceLoad(gShopSubDisplayBgPaletteLoad) != 0
            && MenuGraphics_FinishCharacterLoad(gShopSubDisplayBgCharacterLoad) != 0
            && MenuGraphics_FinishTilemapLoad(gShopSubDisplayBgTilemapLoad) != 0
            && MenuGraphics_FinishResourceLoad(gShopSubDisplayObjPaletteLoad) != 0
            && MenuGraphics_FinishSpriteLoad(gShopSubDisplaySpriteLoad) != 0) {
            break;
        }
        p->cb(1);
    }
    t = Mem_AllocByCategory(0x80, 0);
    gShopRecipePreviewSelection.f44 = t;
    MI_CpuCopy8(gShopSubDisplaySpriteLoad[6] + 0x380, t, 0x80);
    MenuGraphics_UploadSubBgPalette(gShopSubDisplayBgPaletteLoad);
    MenuGraphics_UploadSubBgCharacters(gShopSubDisplayBgCharacterLoad, 0);
    MenuGraphics_UploadSubBgTilemap(gShopSubDisplayBgTilemapLoad, 0);
    MenuGraphics_UploadSubObjPalette(gShopSubDisplayObjPaletteLoad);
    MenuGraphics_UploadSubObjTextures(gShopSubDisplaySpriteLoad);
    Shop_AllocateSubBgIconSlots();
    MenuGraphics_LoadSubResourcePositions(p, 2, gShopPreviewGroupLabelRightX);
    gShop.fc = 1;
    goto cond;
body:
    Shop_UpdateSubDisplayPreviewScroll();
    if (gShopRecipePreviewSelection.flag0 == 1) {
        gShopRecipePreviewSelection.flag0 = 0;
        Shop_DrawSubDisplayPreviewSprites();
        Shop_UpdatePreviewIngredientGroupLabels();
    }
    p->cb(1);
cond:
    if (gShop.f8 == 0) goto body;
}
