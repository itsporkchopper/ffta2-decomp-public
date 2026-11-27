#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

typedef struct { u32 w[10]; } GraphicsLoadWordsAccess;
typedef struct { u8 pad[0xc]; void (*yieldCallback)(u32 a); } YieldCallbackAccess;
typedef struct { u8 pad[0xc]; u32 sharedGraphicsData; u8 pad2[0x2c]; u32 viewGraphicsActive; } ItemInfoGraphicsStateAccess;

extern GraphicsLoadWordsAccess gItemInfoBgPaletteLoad;
extern GraphicsLoadWordsAccess gItemInfoBgCharacterLoad;
extern GraphicsLoadWordsAccess gItemInfoBg0TilemapLoad;
extern GraphicsLoadWordsAccess gItemInfoBg2TilemapLoad;
extern GraphicsLoadWordsAccess gItemInfoSpriteLoad;
extern GraphicsLoadWordsAccess gItemInfoSharedCharacterLoad;
extern GraphicsLoadWordsAccess gItemInfoSharedObjPaletteLoad;
extern u8 gItemInfoFirstStatTilemapLoadPrefix[];
extern u8 gItemInfoFirstStatTilemapScreenOffset[];
extern u8 gItemInfoStatTilemapLoadArrayTail[];
extern u8 gItemInfoFirstStatTilemapLoadPayload[];
extern u32 gItemInfoStatTilemapPointers[];
extern u8 gItemInfoAbilityProgressBarTemplate[];
extern u8 gItemInfoViewLayoutPrefix[];
extern ItemInfoGraphicsStateAccess gItemInfoState;

extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern void MenuGraphics_BeginResourceLoad(void *resource, u32 resourceIndex, u32 allocationCategory);
extern BOOL MenuGraphics_FinishResourceLoad(void *resource);
extern BOOL MenuGraphics_FinishCharacterLoad(void *characters);
extern BOOL MenuGraphics_FinishTilemapLoad(void *tilemap);
extern BOOL MenuGraphics_FinishSpriteLoad(void *spriteResource);
extern void MenuGraphics_UploadSubBgPalette(void *palette);
extern void MenuGraphics_UploadSubObjPalette(void *palette);
extern void MenuGraphics_UploadSubBgCharacters(void *characters, u32 bgIndex);
extern void MenuGraphics_UploadSubBgTilemap(void *tilemap, u32 bgIndex);
extern void MenuGraphics_UploadSubObjTextures(void *spriteResource);
extern void MenuGraphics_ReleaseSubBgTilemap(void *tilemap, u32 bgIndex, u32 clearVram);
extern u32 G2S_GetBG2ScrPtr(void);
extern u32 ResourceHeap_Alloc(u32 heapId, u32 byteCount);
extern void ItemInfo_AllocateItemIconTiles(void);
extern void MenuGraphics_LoadSubResourcePositions(void *yieldContext, u32 sectionIndex, void *destination);

void ItemInfo_LoadViewGraphics(u32 viewSelector, YieldCallbackAccess *yieldContext)
{
    s32 statTilemapIndex;
    s32 tilemapRow;
    u32 tilemapData;
    u32 resourceByteOffset;
    u8 *statTilemapLoad;

    MI_CpuFill8(&gItemInfoBgPaletteLoad, 0, 0x24);
    gItemInfoBgPaletteLoad.w[6] = -1;
    gItemInfoBgPaletteLoad.w[7] = 5;
    MenuGraphics_BeginResourceLoad(&gItemInfoBgPaletteLoad, 0x25, 2);

    MI_CpuFill8(&gItemInfoBgCharacterLoad, 0, 0x24);
    gItemInfoBgCharacterLoad.w[7] = -1;
    gItemInfoBgCharacterLoad.w[8] |= 2;
    MenuGraphics_BeginResourceLoad(&gItemInfoBgCharacterLoad, 0x26, 0);

    MI_CpuFill8(&gItemInfoBg0TilemapLoad, 0, 0x28);
    gItemInfoBg0TilemapLoad.w[7] = -1;
    gItemInfoBg0TilemapLoad.w[8] = 5;

    MI_CpuFill8(&gItemInfoBg2TilemapLoad, 0, 0x28);
    *(u32 *)((u8 *)&gItemInfoBg0TilemapLoad + 0x44) = -1;
    *(u32 *)((u8 *)&gItemInfoBg0TilemapLoad + 0x48) = 5;
    switch (viewSelector) {
    case 0:
        MenuGraphics_BeginResourceLoad(&gItemInfoBg0TilemapLoad, 0x27, 2);
        MenuGraphics_BeginResourceLoad(&gItemInfoBg2TilemapLoad, 0x28, 2);
        break;
    case 1:
        MenuGraphics_BeginResourceLoad(&gItemInfoBg0TilemapLoad, 0x27, 2);
        MenuGraphics_BeginResourceLoad(&gItemInfoBg2TilemapLoad, 0x29, 2);
        break;
    }
    for (;;) {
        yieldContext->yieldCallback(1);
        if (MenuGraphics_FinishResourceLoad(&gItemInfoBgPaletteLoad) == 0) continue;
        if (MenuGraphics_FinishCharacterLoad(&gItemInfoBgCharacterLoad) == 0) continue;
        if (MenuGraphics_FinishTilemapLoad(&gItemInfoBg0TilemapLoad) == 0) continue;
        if (MenuGraphics_FinishTilemapLoad(&gItemInfoBg2TilemapLoad) == 0) continue;
        break;
    }
    MenuGraphics_UploadSubBgPalette(&gItemInfoBgPaletteLoad);
    MenuGraphics_UploadSubBgCharacters(&gItemInfoBgCharacterLoad, 0);
    MenuGraphics_UploadSubBgTilemap(&gItemInfoBg0TilemapLoad, 0);
    MenuGraphics_UploadSubBgTilemap(&gItemInfoBg2TilemapLoad, 2);

    MI_CpuFill8(&gItemInfoSpriteLoad, 0, 0x28);
    gItemInfoSpriteLoad.w[7] = -1;
    gItemInfoSpriteLoad.w[8] = 5;
    MenuGraphics_BeginResourceLoad(&gItemInfoSpriteLoad, 0x2b, 2);

    MI_CpuFill8(&gItemInfoSharedCharacterLoad, 0, 0x24);
    gItemInfoSharedCharacterLoad.w[7] = -1;
    gItemInfoSharedCharacterLoad.w[8] |= 2;
    MenuGraphics_BeginResourceLoad(&gItemInfoSharedCharacterLoad, 0x40, 0);

    MI_CpuFill8(&gItemInfoSharedObjPaletteLoad, 0, 0x24);
    gItemInfoSharedObjPaletteLoad.w[6] = -1;
    gItemInfoSharedObjPaletteLoad.w[7] = 5;
    MenuGraphics_BeginResourceLoad(&gItemInfoSharedObjPaletteLoad, 0x2a, 2);

    for (;;) {
        yieldContext->yieldCallback(1);
        if (MenuGraphics_FinishSpriteLoad(&gItemInfoSpriteLoad) == 0) continue;
        if (MenuGraphics_FinishResourceLoad(&gItemInfoSharedObjPaletteLoad) == 0) continue;
        if (MenuGraphics_FinishCharacterLoad(&gItemInfoSharedCharacterLoad) == 0) continue;
        break;
    }
    MI_CpuCopy8((u8 *)gItemInfoSpriteLoad.w[6] + 0x2d00, gItemInfoAbilityProgressBarTemplate, 0x100);
    MenuGraphics_UploadSubObjPalette(&gItemInfoSharedObjPaletteLoad);
    MenuGraphics_UploadSubObjTextures(&gItemInfoSpriteLoad);
    gItemInfoState.sharedGraphicsData = gItemInfoSharedCharacterLoad.w[6];
    gItemInfoSharedCharacterLoad.w[6] = 0;

    if (viewSelector == 0) {
        statTilemapIndex = 0;
        goto c1;
b1:
        resourceByteOffset = statTilemapIndex * 0x28;
        statTilemapLoad = gItemInfoFirstStatTilemapLoadPrefix + resourceByteOffset;
        MI_CpuFill8(statTilemapLoad, 0, 0x28);
        *(volatile u32 *)(gItemInfoFirstStatTilemapScreenOffset + resourceByteOffset) = -1;
        *(volatile u32 *)(gItemInfoStatTilemapLoadArrayTail + resourceByteOffset) = 5;
        *(volatile u32 *)(gItemInfoFirstStatTilemapLoadPrefix + resourceByteOffset + 0x24) |= 2;
        MenuGraphics_BeginResourceLoad(statTilemapLoad, statTilemapIndex + 0x2c, 0);
        statTilemapIndex++;
c1:
        if (statTilemapIndex < 0x14) goto b1;
        do {
            yieldContext->yieldCallback(1);
            statTilemapIndex = 0;
            goto c2;
b2:
            if (MenuGraphics_FinishTilemapLoad(gItemInfoFirstStatTilemapLoadPrefix + statTilemapIndex * 0x28) == 0) goto d2;
            statTilemapIndex++;
c2:
            if (statTilemapIndex < 0x14) goto b2;
d2:
            ;
        } while (statTilemapIndex != 0x14);
        statTilemapIndex = 0;
        goto c3;
b3:
        if (statTilemapIndex == 0) tilemapData = G2S_GetBG2ScrPtr();
        else tilemapData = *(u32 *)(gItemInfoFirstStatTilemapLoadPayload + (statTilemapIndex - 1) * 0x28);
        gItemInfoStatTilemapPointers[statTilemapIndex] = ResourceHeap_Alloc(4, 0x68);
        tilemapRow = 0;
        goto c4;
b4:
        MI_CpuCopy8((u8 *)tilemapData + ((tilemapRow + 9) * 0x20 + 0xc) * 2, (u8 *)gItemInfoStatTilemapPointers[statTilemapIndex] + tilemapRow * 8, 8);
        tilemapRow++;
c4:
        if (tilemapRow < 0xd) goto b4;
        if (statTilemapIndex > 0) MenuGraphics_ReleaseSubBgTilemap(gItemInfoFirstStatTilemapLoadPrefix + (statTilemapIndex - 1) * 0x28, 2, 0);
        statTilemapIndex++;
c3:
        if (statTilemapIndex < 0x15) goto b3;
    }
    ItemInfo_AllocateItemIconTiles();
    MenuGraphics_LoadSubResourcePositions(yieldContext, 1, gItemInfoViewLayoutPrefix);
    gItemInfoState.viewGraphicsActive = 1;
}
