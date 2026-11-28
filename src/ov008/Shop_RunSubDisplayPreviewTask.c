#include "types.h"

typedef struct {
    u32 pad[3];
    void (*yieldCallback)(u32);
} ShopSubDisplayPreviewTaskPrefixView;

typedef struct {
    u32 f0;
    u32 f4;
    u32 previewStopRequested;
    u32 previewReady;
} ShopPreviewTaskControlPrefixView;

typedef struct {
    u8 pad[0x44];
    u32 subObjIconFallbackBufferAddress;
    u8 pad2[0x4d - 0x48];
    u8 redrawRequested : 1;
} ShopPreviewTaskStatePrefixView;

extern ShopPreviewTaskControlPrefixView gShop;
extern ShopPreviewTaskStatePrefixView gShopRecipePreviewSelection;
extern u32 gShopSubDisplayBgPaletteLoad[];
extern u32 gShopSubDisplayBgCharacterLoad[];
extern u32 gShopSubDisplayBgTilemapLoad[];
extern u32 gShopSubDisplayObjPaletteLoad[];
extern u32 gShopSubDisplaySpriteLoad[];
extern u8 gShopPreviewGroupLabelRightX[];

extern void MenuGraphics_ResetSubDisplay(void);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void MenuGraphics_BeginResourceLoad(void *loadState, u32 resourceIndex, u32 allocationCategory);
extern u32 MenuGraphics_FinishResourceLoad(void *resourceLoadState);
extern u32 MenuGraphics_FinishCharacterLoad(void *characterLoadState);
extern u32 MenuGraphics_FinishTilemapLoad(void *tilemapLoadState);
extern u32 MenuGraphics_FinishSpriteLoad(void *spriteLoadState);
extern u32 Mem_AllocByCategory(u32 signedByteCount, u32 allocationCategory);
extern void MI_CpuCopy8(u32 sourceAddress, u32 destinationAddress, u32 byteCount);
extern void MenuGraphics_UploadSubBgPalette(void *paletteLoadState);
extern void MenuGraphics_UploadSubBgCharacters(void *characterLoadState, u32 bgIndex);
extern void MenuGraphics_UploadSubBgTilemap(void *tilemapLoadState, u32 bgIndex);
extern void MenuGraphics_UploadSubObjPalette(void *paletteLoadState);
extern void MenuGraphics_UploadSubObjTextures(void *spriteLoadState);
extern void Shop_AllocateSubBgIconSlots(void);
extern void MenuGraphics_LoadSubResourcePositions(ShopSubDisplayPreviewTaskPrefixView *task, u32 sectionIndex, void *destination);
extern void Shop_UpdateSubDisplayPreviewScroll(void);
extern void Shop_DrawSubDisplayPreviewSprites(void);
extern void Shop_UpdatePreviewIngredientGroupLabels(void);

void Shop_RunSubDisplayPreviewTask(ShopSubDisplayPreviewTaskPrefixView *task)
{
    u32 fallbackIconBufferAddress;
    gShop.previewStopRequested = 0;
    gShop.previewReady = 0;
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
        task->yieldCallback(1);
    }
    fallbackIconBufferAddress = Mem_AllocByCategory(0x80, 0);
    gShopRecipePreviewSelection.subObjIconFallbackBufferAddress = fallbackIconBufferAddress;
    MI_CpuCopy8(gShopSubDisplaySpriteLoad[6] + 0x380, fallbackIconBufferAddress, 0x80);
    MenuGraphics_UploadSubBgPalette(gShopSubDisplayBgPaletteLoad);
    MenuGraphics_UploadSubBgCharacters(gShopSubDisplayBgCharacterLoad, 0);
    MenuGraphics_UploadSubBgTilemap(gShopSubDisplayBgTilemapLoad, 0);
    MenuGraphics_UploadSubObjPalette(gShopSubDisplayObjPaletteLoad);
    MenuGraphics_UploadSubObjTextures(gShopSubDisplaySpriteLoad);
    Shop_AllocateSubBgIconSlots();
    MenuGraphics_LoadSubResourcePositions(task, 2, gShopPreviewGroupLabelRightX);
    gShop.previewReady = 1;
    goto cond;
body:
    Shop_UpdateSubDisplayPreviewScroll();
    if (gShopRecipePreviewSelection.redrawRequested == 1) {
        gShopRecipePreviewSelection.redrawRequested = 0;
        Shop_DrawSubDisplayPreviewSprites();
        Shop_UpdatePreviewIngredientGroupLabels();
    }
    task->yieldCallback(1);
cond:
    if (gShop.previewStopRequested == 0) goto body;
}
