#include "types.h"
typedef struct { u32 paletteCycleCountdown; u32 animatedPaletteDataAddress; u32 resourcesReady; u32 taskStarted; u32 stopRequested; } MenuGraphicsSubTilemapSceneControlPrefixView;
typedef struct { u8 pad[0xc]; void (*wait)(s32); } MenuGraphicsSubTilemapTaskContextPrefix;
extern MenuGraphicsSubTilemapSceneControlPrefixView gMenuGraphicsSubTilemapSceneControl;
extern u8 gMenuGraphicsSubBg0TilemapLoadPrefix[], gMenuGraphicsSubBg0TilemapScreenOffset[], gMenuGraphicsSubBg0TilemapHeapAndFlags[], gMenuGraphicsSubTilemapSceneBg1TilemapResource[], gMenuGraphicsSubTilemapSceneBg2TilemapResource[], gMenuGraphicsSubTilemapSceneBg3TilemapResource[];
extern u8 gMenuGraphicsSubTilemapSceneObjPaletteResource[], gMenuGraphicsSubTilemapSceneSpriteResource[], gMenuGraphicsSubTilemapSceneBg2CharacterResource[], gMenuGraphicsSubTilemapSceneBg0CharacterResource[], gMenuGraphicsSubTilemapSceneAnimatedPaletteResource[], gMenuGraphicsSubTilemapSceneBgPaletteResource[];
extern u8 gMenuGraphicsSubBgPaletteCycleColors[], gMenuGraphicsSubBgPaletteCycleRepeatColors[];
#define I(sym, off) (*(s32 *)((sym) + (off)))
#define U(sym, off) (*(u8 **)((sym) + (off)))
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern void MI_CpuCopy8(void *source, void *destination, s32 byteCount);
extern void Bg_ConfigureSubLayout(s32 layoutId);
extern void MenuGraphics_ResetSubDisplay(void);
extern void MenuGraphics_BeginResourceLoad(void *resourceLoadContext, s32 resourceId, s32 allocationCategory);
extern s32 MenuGraphics_GetSavedSubTilemapVariant(void);
extern s32 SaveData_GetFlaggedEntryCount(void);
extern s32 MenuGraphics_FinishResourceLoad(void *resourceDescriptor);
extern s32 MenuGraphics_FinishCharacterLoad(void *characterResource);
extern s32 MenuGraphics_FinishTilemapLoad(void *tilemapResource);
extern s32 MenuGraphics_FinishSpriteLoad(void *spriteResource);
extern void MenuGraphics_UpdateSubTilemapSectionMasks(void);
extern void MenuGraphics_UploadSubBgPalette(void *paletteResource);
extern void *Mem_AllocSigned(s32 heapId, s32 signedByteCount);
extern void MenuGraphics_ReleaseSubBgPalette(void *paletteResource, s32 clearPalette);
extern void DC_FlushRange(s32 address, s32 byteCount);
extern void GXS_LoadBG0Char(s32 sourceAddress, s32 destinationByteOffset, s32 byteCount);
extern void GXS_LoadBG2Char(s32 sourceAddress, s32 destinationByteOffset, s32 byteCount);
extern void Mem_FreeThunk(s32 allocationAddress);
extern void MenuGraphics_UploadSubBgTilemap(void *tilemapResource, s32 bgIndex);
extern void MenuGraphics_UploadSubObjPalette(void *paletteResource);
extern void MenuGraphics_UploadSubObjTextures(void *spriteResource);
extern void SubOam_ClearRange(s32 firstOamIndex, s32 lastOamIndex);
extern void MenuGraphics_UpdateSubPaletteAndSpriteAnimation(void);
extern void MenuGraphics_UpdateSubBgPaletteCycle(void);
extern void MenuGraphics_DrawSubSprites(s32 startOamIndex, u8 *spriteList, s32 xOffset, s32 yOffset, s32 priority, s32 f, s32 paletteOverride, s32 h);
extern void MenuGraphics_QueueSubOam(void);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void MenuGraphics_RunSubTilemapSceneTask(MenuGraphicsSubTilemapTaskContextPrefix *taskContext)
{
    s32 backgroundIndex;
    s32 tilemapResourceByteOffset;
    s32 t;
    s32 entryCountSpriteTier;
    s32 flaggedEntryCount;
    s32 bg1TilemapVariant;
    s32 neg;
    s32 one;
    if (gMenuGraphicsSubTilemapSceneControl.taskStarted != 0) return;
    gMenuGraphicsSubTilemapSceneControl.taskStarted = 1;
    gMenuGraphicsSubTilemapSceneControl.resourcesReady = 0;
    taskContext->wait(2);
    gMenuGraphicsSubTilemapSceneControl.stopRequested = 0;
    Bg_ConfigureSubLayout(1);
    MenuGraphics_ResetSubDisplay();
    MI_CpuFill8(gMenuGraphicsSubTilemapSceneBgPaletteResource, 0, 0x24);
    I(gMenuGraphicsSubTilemapSceneBgPaletteResource, 0x18) = -1;
    I(gMenuGraphicsSubTilemapSceneBgPaletteResource, 0x1c) = 5;
    MI_CpuFill8(gMenuGraphicsSubTilemapSceneAnimatedPaletteResource, 0, 0x24);
    I(gMenuGraphicsSubTilemapSceneAnimatedPaletteResource, 0x18) = -1;
    I(gMenuGraphicsSubTilemapSceneAnimatedPaletteResource, 0x1c) = 5;
    MI_CpuFill8(gMenuGraphicsSubTilemapSceneBg0CharacterResource, 0, 0x24);
    I(gMenuGraphicsSubTilemapSceneBg0CharacterResource, 0x1c) = -1;
    MI_CpuFill8(gMenuGraphicsSubTilemapSceneBg2CharacterResource, 0, 0x24);
    I(gMenuGraphicsSubTilemapSceneBg2CharacterResource, 0x1c) = -1;
    backgroundIndex = 0;
    goto c1;
b1:
    tilemapResourceByteOffset = backgroundIndex * 0x28;
    MI_CpuFill8(gMenuGraphicsSubBg0TilemapLoadPrefix + tilemapResourceByteOffset, 0, 0x28);
    I(gMenuGraphicsSubBg0TilemapScreenOffset, tilemapResourceByteOffset) = -1;
    I(gMenuGraphicsSubBg0TilemapHeapAndFlags, tilemapResourceByteOffset) = 5;
    backgroundIndex++;
c1:
    if (backgroundIndex < 4) goto b1;
    MI_CpuFill8(gMenuGraphicsSubTilemapSceneObjPaletteResource, 0, 0x24);
    I(gMenuGraphicsSubTilemapSceneObjPaletteResource, 0x18) = -1;
    I(gMenuGraphicsSubTilemapSceneObjPaletteResource, 0x1c) = 5;
    MI_CpuFill8(gMenuGraphicsSubTilemapSceneSpriteResource, 0, 0x28);
    I(gMenuGraphicsSubTilemapSceneSpriteResource, 0x1c) = -1;
    I(gMenuGraphicsSubTilemapSceneSpriteResource, 0x20) = 5;
    MenuGraphics_BeginResourceLoad(gMenuGraphicsSubTilemapSceneBgPaletteResource, 0x11, 2);
    MenuGraphics_BeginResourceLoad(gMenuGraphicsSubTilemapSceneAnimatedPaletteResource, 0x12, 2);
    MenuGraphics_BeginResourceLoad(gMenuGraphicsSubTilemapSceneBg0CharacterResource, 0x13, 2);
    MenuGraphics_BeginResourceLoad(gMenuGraphicsSubTilemapSceneBg2CharacterResource, 0x14, 2);
    if (MenuGraphics_GetSavedSubTilemapVariant() == 0) {
        MenuGraphics_BeginResourceLoad(gMenuGraphicsSubBg0TilemapLoadPrefix, 0x15, 2);
        *(vu32 *)0x4001000 = (*(vu32 *)0x4001000 & ~0x1f00) | 0x100;
    } else {
        MenuGraphics_BeginResourceLoad(gMenuGraphicsSubBg0TilemapLoadPrefix, 0x16, 2);
        *(vu32 *)0x4001000 = (*(vu32 *)0x4001000 & ~0x1f00) | 0x1f00;
    }
    flaggedEntryCount = SaveData_GetFlaggedEntryCount();
    if ((u32)flaggedEntryCount >= 0x12c) {
        bg1TilemapVariant = 9;
    } else {
        bg1TilemapVariant = (u8)((flaggedEntryCount % 50) / 5);
    }
    if (bg1TilemapVariant != 0) MenuGraphics_BeginResourceLoad(gMenuGraphicsSubTilemapSceneBg1TilemapResource, bg1TilemapVariant + 0x16, 2);
    MenuGraphics_BeginResourceLoad(gMenuGraphicsSubTilemapSceneBg2TilemapResource, 0x21, 2);
    MenuGraphics_BeginResourceLoad(gMenuGraphicsSubTilemapSceneBg3TilemapResource, 0x22, 2);
    MenuGraphics_BeginResourceLoad(gMenuGraphicsSubTilemapSceneObjPaletteResource, 0x23, 2);
    MenuGraphics_BeginResourceLoad(gMenuGraphicsSubTilemapSceneSpriteResource, 0x24, 2);
top:
    if (MenuGraphics_FinishResourceLoad(gMenuGraphicsSubTilemapSceneBgPaletteResource) == 0
        || MenuGraphics_FinishResourceLoad(gMenuGraphicsSubTilemapSceneAnimatedPaletteResource) == 0
        || MenuGraphics_FinishCharacterLoad(gMenuGraphicsSubTilemapSceneBg0CharacterResource) == 0
        || MenuGraphics_FinishCharacterLoad(gMenuGraphicsSubTilemapSceneBg2CharacterResource) == 0
        || MenuGraphics_FinishTilemapLoad(gMenuGraphicsSubBg0TilemapLoadPrefix) == 0
        || MenuGraphics_FinishTilemapLoad(gMenuGraphicsSubTilemapSceneBg1TilemapResource) == 0
        || MenuGraphics_FinishTilemapLoad(gMenuGraphicsSubTilemapSceneBg2TilemapResource) == 0
        || MenuGraphics_FinishTilemapLoad(gMenuGraphicsSubTilemapSceneBg3TilemapResource) == 0
        || MenuGraphics_FinishResourceLoad(gMenuGraphicsSubTilemapSceneObjPaletteResource) == 0
        || MenuGraphics_FinishSpriteLoad(gMenuGraphicsSubTilemapSceneSpriteResource) == 0) {
        taskContext->wait(1);
        goto top;
    }
    MenuGraphics_UpdateSubTilemapSectionMasks();
    MI_CpuCopy8(U(gMenuGraphicsSubTilemapSceneBgPaletteResource, 0x14) + 0x1a2, gMenuGraphicsSubBgPaletteCycleColors, 0x1e);
    MI_CpuCopy8(U(gMenuGraphicsSubTilemapSceneBgPaletteResource, 0x14) + 0x1a2, gMenuGraphicsSubBgPaletteCycleRepeatColors, 0x1e);
    MenuGraphics_UploadSubBgPalette(gMenuGraphicsSubTilemapSceneBgPaletteResource);
    gMenuGraphicsSubTilemapSceneControl.animatedPaletteDataAddress = (u32)Mem_AllocSigned(3, I(gMenuGraphicsSubTilemapSceneAnimatedPaletteResource, 0x10));
    MI_CpuCopy8(U(gMenuGraphicsSubTilemapSceneAnimatedPaletteResource, 0x14), (void *)gMenuGraphicsSubTilemapSceneControl.animatedPaletteDataAddress, I(gMenuGraphicsSubTilemapSceneAnimatedPaletteResource, 0x10));
    MenuGraphics_ReleaseSubBgPalette(gMenuGraphicsSubTilemapSceneAnimatedPaletteResource, 0);
    DC_FlushRange(I(gMenuGraphicsSubTilemapSceneBg0CharacterResource, 0x18), I(gMenuGraphicsSubTilemapSceneBg0CharacterResource, 0x14));
    GXS_LoadBG0Char(I(gMenuGraphicsSubTilemapSceneBg0CharacterResource, 0x18), 0, I(gMenuGraphicsSubTilemapSceneBg0CharacterResource, 0x14));
    Mem_FreeThunk(I(gMenuGraphicsSubTilemapSceneBg0CharacterResource, 0x18));
    I(gMenuGraphicsSubTilemapSceneBg0CharacterResource, 0x18) = 0;
    DC_FlushRange(I(gMenuGraphicsSubTilemapSceneBg2CharacterResource, 0x18), I(gMenuGraphicsSubTilemapSceneBg2CharacterResource, 0x14));
    GXS_LoadBG2Char(I(gMenuGraphicsSubTilemapSceneBg2CharacterResource, 0x18), 0, I(gMenuGraphicsSubTilemapSceneBg2CharacterResource, 0x14));
    Mem_FreeThunk(I(gMenuGraphicsSubTilemapSceneBg2CharacterResource, 0x18));
    I(gMenuGraphicsSubTilemapSceneBg2CharacterResource, 0x18) = 0;
    MenuGraphics_UploadSubBgTilemap(gMenuGraphicsSubBg0TilemapLoadPrefix, 0);
    if (bg1TilemapVariant != 0) MenuGraphics_UploadSubBgTilemap(gMenuGraphicsSubTilemapSceneBg1TilemapResource, 1);
    MenuGraphics_UploadSubBgTilemap(gMenuGraphicsSubTilemapSceneBg2TilemapResource, 2);
    MenuGraphics_UploadSubBgTilemap(gMenuGraphicsSubTilemapSceneBg3TilemapResource, 3);
    MenuGraphics_UploadSubObjPalette(gMenuGraphicsSubTilemapSceneObjPaletteResource);
    MenuGraphics_UploadSubObjTextures(gMenuGraphicsSubTilemapSceneSpriteResource);
    gMenuGraphicsSubTilemapSceneControl.resourcesReady = 1;
    neg = -1;
    one = 1;
    goto c2;
b2:
    SubOam_ClearRange(0, neg);
    MenuGraphics_UpdateSubPaletteAndSpriteAnimation();
    MenuGraphics_UpdateSubBgPaletteCycle();
    entryCountSpriteTier = (u8)(flaggedEntryCount / 50);
    if ((u32)entryCountSpriteTier > 5) entryCountSpriteTier = 5;
    if (entryCountSpriteTier != 0) MenuGraphics_DrawSubSprites(neg, U(gMenuGraphicsSubTilemapSceneSpriteResource, 0xc) + (entryCountSpriteTier - 1) * 8, 0x80, 0x60, 0, one, neg, 0);
    MenuGraphics_QueueSubOam();
    taskContext->wait(1);
c2:
    if (gMenuGraphicsSubTilemapSceneControl.stopRequested == 0) goto b2;
}
