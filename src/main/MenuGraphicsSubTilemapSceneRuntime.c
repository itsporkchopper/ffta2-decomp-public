#include "menu_graphics_scene_task.h"
#include "task.h"
#include "menu_graphics_sub_tilemap_scene_storage.h"

typedef struct {
    u32 paletteAnimationPosition;
    s8 paletteAnimationStep;
} MenuGraphicsPaletteAnimationStateView;

typedef struct { u8 a, b; } MenuGraphicsSubSpriteYPositionPair;
typedef struct { MenuGraphicsSubSpriteYPositionPair p[10]; } MenuGraphicsSubSpriteYTableCopyView;

typedef struct {
    u32 pad : 8;
    u32 layerDisplayEnableBits : 5;
} MenuGraphicsSubBlendTargetView;

/* Tilemap load states for sub BG0-BG3, 0x28 bytes apart; the code also
   reaches BG1-BG3 and two BG0 fields through their own symbols. */
extern MenuGraphicsTilemapResource gMenuGraphicsSubBg0TilemapLoadPrefix[];
extern MenuGraphicsTilemapResource gMenuGraphicsSubTilemapSceneBg1TilemapResource;
extern MenuGraphicsTilemapResource gMenuGraphicsSubTilemapSceneBg2TilemapResource;
extern MenuGraphicsTilemapResource gMenuGraphicsSubTilemapSceneBg3TilemapResource;
extern u8 gMenuGraphicsSubBg0TilemapScreenOffset[], gMenuGraphicsSubBg0TilemapHeapAndFlags[];
extern MenuGraphicsPaletteResource gMenuGraphicsSubTilemapSceneObjPaletteResource;
extern MenuGraphicsPaletteResource gMenuGraphicsSubTilemapSceneAnimatedPaletteResource;
extern MenuGraphicsPaletteResource gMenuGraphicsSubTilemapSceneBgPaletteResource;
extern MenuGraphicsCharacterResource gMenuGraphicsSubTilemapSceneBg2CharacterResource;
extern MenuGraphicsCharacterResource gMenuGraphicsSubTilemapSceneBg0CharacterResource;
extern MenuGraphicsPaletteAnimationStateView gMenuGraphicsSubPaletteAnimationStateStorage;
extern const MenuGraphicsSubSpriteYTableCopyView gMenuGraphicsAnimatedSubSpriteYPositions;
extern const u16 (gMenuGraphicsFirstSubTilemapSectionStartIndex[]);
extern const u16 (gMenuGraphicsFirstSubTilemapSectionWidth[]);
extern const u16 (gMenuGraphicsFirstSubTilemapSectionHeight[]);
extern char abs_000001a2[];

extern s32 MenuGraphics_GetSavedSubTilemapVariant(void);
extern s32 EventScript_GetSavedEventState(void);
extern s32 SaveData_GetFlaggedEntryCount(void);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern void MI_CpuCopy8(void *source, void *destination, s32 byteCount);
extern void TransferQueue_Push(s32 operationId, s32 destination, void *sourceData, s32 byteCount);
extern s32 Graphics_IsScreenFadeComplete(s32 screenSelector);
extern void G2x_SetBlendAlpha_(u32 blendRegistersAddress, s32 firstTargetMask, s32 secondTargetMask, s32 coefficientA, s32 coefficientB);
extern void MenuGraphics_DrawSubSprites(s32 startOamIndex, void *spriteList, s32 xOffset, s32 yOffset, s32 priority, s32 colorMode, s32 paletteOverride, s32 objMode);
extern void Bg_ConfigureSubLayout(s32 layoutId);
extern void MenuGraphics_ResetSubDisplay(void);
extern void MenuGraphics_BeginResourceLoad(void *resourceLoadContext, s32 resourceId, s32 allocationCategory);
extern s32 MenuGraphics_FinishResourceLoad(MenuGraphicsPaletteResource *resourceDescriptor);
extern s32 MenuGraphics_FinishCharacterLoad(MenuGraphicsCharacterResource *characterResource);
extern s32 MenuGraphics_FinishTilemapLoad(MenuGraphicsTilemapResource *tilemapResource);
extern s32 MenuGraphics_FinishSpriteLoad(MenuGraphicsSpriteResource *spriteResource);
extern void MenuGraphics_UploadSubBgPalette(MenuGraphicsPaletteResource *paletteResource);
extern void *Mem_AllocSigned(s32 heapId, s32 signedByteCount);
extern void Mem_FreeThunk(s32 allocationAddress);
extern void DC_FlushRange(s32 address, s32 byteCount);
extern void GXS_LoadBG0Char(s32 sourceAddress, s32 destinationByteOffset, s32 byteCount);
extern void GXS_LoadBG2Char(s32 sourceAddress, s32 destinationByteOffset, s32 byteCount);
extern void MenuGraphics_UploadSubBgTilemap(MenuGraphicsTilemapResource *tilemapResource, u32 bgIndex);
extern void MenuGraphics_UploadSubObjPalette(MenuGraphicsPaletteResource *paletteResource);
extern void MenuGraphics_UploadSubObjTextures(MenuGraphicsSpriteResource *spriteResource);
extern void SubOam_ClearRange(s32 firstOamIndex, s32 lastOamIndex);
extern void MenuGraphics_QueueSubOam(void);
extern void MenuGraphics_ReleaseSubBgPalette(MenuGraphicsPaletteResource *paletteResource, s32 clearPalette);
extern void MenuGraphics_ReleaseSubBgCharacters(MenuGraphicsCharacterResource *, u32, s32);
extern void MenuGraphics_ReleaseSubBgTilemap(MenuGraphicsTilemapResource *, u32, s32);
extern void MenuGraphics_ReleaseSubObjPalette(MenuGraphicsPaletteResource *, s32);
extern void MenuGraphics_ReleaseSprites(MenuGraphicsSpriteResource *, s32);
extern void MenuGraphics_QueueSubBgTilemap(MenuGraphicsTilemapResource *, u32);
extern s32 MenuGraphics_PollTilemapTransfer(MenuGraphicsTilemapResource *);

void MenuGraphics_UpdateSubBgPaletteCycle(void)
{
    if (MenuGraphics_GetSavedSubTilemapVariant() == 0) return;
    gMenuGraphicsSubTilemapSceneControl.paletteCycleCountdown--;
    if (gMenuGraphicsSubTilemapSceneControl.paletteCycleCountdown == -1) gMenuGraphicsSubTilemapSceneControl.paletteCycleCountdown = 0x59;
    MI_CpuCopy8(&gMenuGraphicsSubBgPaletteCycleColors[gMenuGraphicsSubTilemapSceneControl.paletteCycleCountdown / 6], gMenuGraphicsSubBgPaletteCycleUploadBuffer, 0x1e);
    TransferQueue_Push(0x1f, 0x1a2, gMenuGraphicsSubBgPaletteCycleUploadBuffer, 0x1e);
}

void MenuGraphics_UpdateSubPaletteAndSpriteAnimation(void)
{
    s32 subTilemapVariant = MenuGraphics_GetSavedSubTilemapVariant();
    u16 *animatedPaletteData;
    u32 nextPaletteAnimationPosition;
    u32 paletteHalfwordOffset;
    u32 paletteCycleCount;
    u32 spriteAnimationCount;
    MenuGraphicsSubSpriteYTableCopyView spriteYPositions;
    if ((subTilemapVariant & 1) == 0 && subTilemapVariant != 4) return;
    if (subTilemapVariant == 4 && EventScript_GetSavedEventState() != 0x6e) return;
    animatedPaletteData = gMenuGraphicsSubTilemapSceneControl.animatedPaletteData;
    if (animatedPaletteData == 0) return;
    nextPaletteAnimationPosition = gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationPosition + gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationStep;
    gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationPosition = nextPaletteAnimationPosition;
    if (subTilemapVariant == 3) {
        if (nextPaletteAnimationPosition == 0x20) {
            gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationStep = -1;
            gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationPosition = 0x1b;
        } else if (nextPaletteAnimationPosition == 0) {
            gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationStep = 1;
            gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationPosition = nextPaletteAnimationPosition + 1;
        }
        paletteHalfwordOffset = (gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationPosition >> 2) << 4;
    } else {
        paletteCycleCount = gMenuGraphicsSubTilemapSceneControl.paletteLowerBoundVisitCount;
        if (paletteCycleCount < 3) {
            if (nextPaletteAnimationPosition == 0x18) {
                gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationStep = -1;
                gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationPosition = 0x14;
            } else if (nextPaletteAnimationPosition == 0) {
                gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationStep = 1;
                gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationPosition = 2;
                gMenuGraphicsSubTilemapSceneControl.paletteLowerBoundVisitCount = paletteCycleCount + 1;
            }
        } else if (nextPaletteAnimationPosition == 0x30) {
            gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationPosition = nextPaletteAnimationPosition - 1;
        }
        paletteHalfwordOffset = (gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationPosition / 3) << 4;
    }
    TransferQueue_Push(0x1f, 0x1e0, animatedPaletteData + paletteHalfwordOffset, 0x20);
    if (gMenuGraphicsSubTilemapSceneControl.paletteUpdateCount++ <= 0x14) return;
    if (Graphics_IsScreenFadeComplete(2) == 0) return;
    spriteAnimationCount = gMenuGraphicsSubTilemapSceneControl.spriteAnimationTick;
    if (spriteAnimationCount >= 0x6e) return;
    if (subTilemapVariant == 3) return;
    spriteYPositions = gMenuGraphicsAnimatedSubSpriteYPositions;
    {
        s32 spriteOffsetX = 0x58;
        if ((u32)subTilemapVariant > 0x14) spriteOffsetX = 0xc8;
        MenuGraphics_DrawSubSprites(-1, gMenuGraphicsSubTilemapSceneSpriteResource.spriteLoad.lists + (spriteAnimationCount / 2 + 5), spriteOffsetX, ((u8 *)&spriteYPositions)[(subTilemapVariant - 1) / 2], 0, 1, -1, 1);
    }
    gMenuGraphicsSubTilemapSceneControl.spriteAnimationTick++;
    G2x_SetBlendAlpha_(0x4001050, 0, 0x1f, 6, 8);
}

#define T(t, o) (*(const u16 *)((const u8 *)(t) + (o)))
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
void MenuGraphics_UpdateSubTilemapSectionMasks(void)
{
    s32 z;
    s32 fillValue;
    s32 lim;
    const u8 *tw;
    const u8 *tc;
    s32 sectionRecordOffset;
    s32 i;
    s32 j;
    s32 k;
    u8 *b;
    u8 *dst;
    s32 subTilemapVariant;
    u8 *a;
    a = gMenuGraphicsSubBg0TilemapLoadPrefix[2].tilemapData;
    b = gMenuGraphicsSubBg0TilemapLoadPrefix[3].tilemapData;
    if (a == 0 || b == 0) return;
    subTilemapVariant = MenuGraphics_GetSavedSubTilemapVariant();
    if (subTilemapVariant == 0) return;
    i = 0;
    lim = (subTilemapVariant + 1) / 2;
    goto c1;
b1:
    if (i > lim - 1) {
        tc = (const u8 *)gMenuGraphicsFirstSubTilemapSectionStartIndex;
        fillValue = 0;
        tw = (const u8 *)gMenuGraphicsFirstSubTilemapSectionWidth;
        sectionRecordOffset = i * 6;
        dst = (i & 1) == 0 ? a : b;
        j = 0;
        goto c2;
b2:
        MI_CpuFill8(dst + (T(tc, sectionRecordOffset) + j * 32) * 2, fillValue, T(tw, sectionRecordOffset) * 2);
        j++;
c2:
        if (j < T(gMenuGraphicsFirstSubTilemapSectionHeight, sectionRecordOffset)) goto b2;
    }
    i++;
c1:
    if (i < 0x14) goto b1;
    if ((subTilemapVariant & 1) == 0) {
        if (subTilemapVariant != 4) return;
        if (EventScript_GetSavedEventState() != 0x6e) return;
    }
    tc = (const u8 *)gMenuGraphicsFirstSubTilemapSectionWidth;
    k = (subTilemapVariant - 1) / 2;
    if (k & 1) a = b;
    i = 0;
    dst = a;
    goto c3;
b3:
    j = z;
    goto c4;
b4:
    {
        u16 *tilemapEntry = (u16 *)dst + (T(gMenuGraphicsFirstSubTilemapSectionStartIndex, k * 6) + i * 32 + j);
        *tilemapEntry = (*tilemapEntry & 0xfff) | 0xf000;
        j++;
    }
c4:
    if (j < T(tc, k * 6)) goto b4;
    i++;
c3:
    z = 0;
    tw = (const u8 *)gMenuGraphicsFirstSubTilemapSectionHeight;
    if (i < T(tw, k * 6)) goto b3;
}
#pragma opt_propagation reset
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset
#undef T

#define I(sym, off) (*(s32 *)((u8 *)&(sym) + (off)))
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
void MenuGraphics_RunSubTilemapSceneTask(MenuGraphicsTaskYieldContextPrefix *taskContext)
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
    taskContext->yieldToScheduler(2);
    gMenuGraphicsSubTilemapSceneControl.stopRequested = 0;
    Bg_ConfigureSubLayout(1);
    MenuGraphics_ResetSubDisplay();
    MI_CpuFill8(&gMenuGraphicsSubTilemapSceneBgPaletteResource, 0, sizeof(gMenuGraphicsSubTilemapSceneBgPaletteResource));
    gMenuGraphicsSubTilemapSceneBgPaletteResource.paletteOffset = -1;
    gMenuGraphicsSubTilemapSceneBgPaletteResource.heapId = 5;
    MI_CpuFill8(&gMenuGraphicsSubTilemapSceneAnimatedPaletteResource, 0, sizeof(gMenuGraphicsSubTilemapSceneAnimatedPaletteResource));
    gMenuGraphicsSubTilemapSceneAnimatedPaletteResource.paletteOffset = -1;
    gMenuGraphicsSubTilemapSceneAnimatedPaletteResource.heapId = 5;
    MI_CpuFill8(&gMenuGraphicsSubTilemapSceneBg0CharacterResource, 0, sizeof(gMenuGraphicsSubTilemapSceneBg0CharacterResource));
    gMenuGraphicsSubTilemapSceneBg0CharacterResource.characterOffset = -1;
    MI_CpuFill8(&gMenuGraphicsSubTilemapSceneBg2CharacterResource, 0, sizeof(gMenuGraphicsSubTilemapSceneBg2CharacterResource));
    gMenuGraphicsSubTilemapSceneBg2CharacterResource.characterOffset = -1;
    backgroundIndex = 0;
    goto c1;
b1:
    tilemapResourceByteOffset = backgroundIndex * sizeof(MenuGraphicsTilemapResource);
    MI_CpuFill8((u8 *)gMenuGraphicsSubBg0TilemapLoadPrefix + tilemapResourceByteOffset, 0, sizeof(MenuGraphicsTilemapResource));
    I(gMenuGraphicsSubBg0TilemapScreenOffset, tilemapResourceByteOffset) = -1;
    I(gMenuGraphicsSubBg0TilemapHeapAndFlags, tilemapResourceByteOffset) = 5;
    backgroundIndex++;
c1:
    if (backgroundIndex < 4) goto b1;
    MI_CpuFill8(&gMenuGraphicsSubTilemapSceneObjPaletteResource, 0, sizeof(gMenuGraphicsSubTilemapSceneObjPaletteResource));
    gMenuGraphicsSubTilemapSceneObjPaletteResource.paletteOffset = -1;
    gMenuGraphicsSubTilemapSceneObjPaletteResource.heapId = 5;
    MI_CpuFill8(&gMenuGraphicsSubTilemapSceneSpriteResource.spriteLoad, 0, sizeof(gMenuGraphicsSubTilemapSceneSpriteResource.spriteLoad));
    gMenuGraphicsSubTilemapSceneSpriteResource.spriteLoad.textureOffset = -1;
    gMenuGraphicsSubTilemapSceneSpriteResource.spriteLoad.heapId = 5;
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsSubTilemapSceneBgPaletteResource, 0x11, 2);
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsSubTilemapSceneAnimatedPaletteResource, 0x12, 2);
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsSubTilemapSceneBg0CharacterResource, 0x13, 2);
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsSubTilemapSceneBg2CharacterResource, 0x14, 2);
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
    if (bg1TilemapVariant != 0) MenuGraphics_BeginResourceLoad(&gMenuGraphicsSubTilemapSceneBg1TilemapResource, bg1TilemapVariant + 0x16, 2);
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsSubTilemapSceneBg2TilemapResource, 0x21, 2);
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsSubTilemapSceneBg3TilemapResource, 0x22, 2);
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsSubTilemapSceneObjPaletteResource, 0x23, 2);
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsSubTilemapSceneSpriteResource.spriteLoad, 0x24, 2);
top:
    if (MenuGraphics_FinishResourceLoad(&gMenuGraphicsSubTilemapSceneBgPaletteResource) == 0
        || MenuGraphics_FinishResourceLoad(&gMenuGraphicsSubTilemapSceneAnimatedPaletteResource) == 0
        || MenuGraphics_FinishCharacterLoad(&gMenuGraphicsSubTilemapSceneBg0CharacterResource) == 0
        || MenuGraphics_FinishCharacterLoad(&gMenuGraphicsSubTilemapSceneBg2CharacterResource) == 0
        || MenuGraphics_FinishTilemapLoad(gMenuGraphicsSubBg0TilemapLoadPrefix) == 0
        || MenuGraphics_FinishTilemapLoad(&gMenuGraphicsSubTilemapSceneBg1TilemapResource) == 0
        || MenuGraphics_FinishTilemapLoad(&gMenuGraphicsSubTilemapSceneBg2TilemapResource) == 0
        || MenuGraphics_FinishTilemapLoad(&gMenuGraphicsSubTilemapSceneBg3TilemapResource) == 0
        || MenuGraphics_FinishResourceLoad(&gMenuGraphicsSubTilemapSceneObjPaletteResource) == 0
        || MenuGraphics_FinishSpriteLoad(&gMenuGraphicsSubTilemapSceneSpriteResource.spriteLoad) == 0) {
        taskContext->yieldToScheduler(1);
        goto top;
    }
    MenuGraphics_UpdateSubTilemapSectionMasks();
    MI_CpuCopy8(gMenuGraphicsSubTilemapSceneBgPaletteResource.paletteData + 0x1a2, gMenuGraphicsSubBgPaletteCycleColors, 0x1e);
    MI_CpuCopy8(gMenuGraphicsSubTilemapSceneBgPaletteResource.paletteData + 0x1a2, gMenuGraphicsSubBgPaletteCycleRepeatColors, 0x1e);
    MenuGraphics_UploadSubBgPalette(&gMenuGraphicsSubTilemapSceneBgPaletteResource);
    gMenuGraphicsSubTilemapSceneControl.animatedPaletteData = (u16 *)Mem_AllocSigned(3, gMenuGraphicsSubTilemapSceneAnimatedPaletteResource.paletteByteCount);
    MI_CpuCopy8(gMenuGraphicsSubTilemapSceneAnimatedPaletteResource.paletteData, (void *)gMenuGraphicsSubTilemapSceneControl.animatedPaletteData, gMenuGraphicsSubTilemapSceneAnimatedPaletteResource.paletteByteCount);
    MenuGraphics_ReleaseSubBgPalette(&gMenuGraphicsSubTilemapSceneAnimatedPaletteResource, 0);
    DC_FlushRange((s32)gMenuGraphicsSubTilemapSceneBg0CharacterResource.characterData, gMenuGraphicsSubTilemapSceneBg0CharacterResource.characterByteCount);
    GXS_LoadBG0Char((s32)gMenuGraphicsSubTilemapSceneBg0CharacterResource.characterData, 0, gMenuGraphicsSubTilemapSceneBg0CharacterResource.characterByteCount);
    Mem_FreeThunk((s32)gMenuGraphicsSubTilemapSceneBg0CharacterResource.characterData);
    gMenuGraphicsSubTilemapSceneBg0CharacterResource.characterData = 0;
    DC_FlushRange((s32)gMenuGraphicsSubTilemapSceneBg2CharacterResource.characterData, gMenuGraphicsSubTilemapSceneBg2CharacterResource.characterByteCount);
    GXS_LoadBG2Char((s32)gMenuGraphicsSubTilemapSceneBg2CharacterResource.characterData, 0, gMenuGraphicsSubTilemapSceneBg2CharacterResource.characterByteCount);
    Mem_FreeThunk((s32)gMenuGraphicsSubTilemapSceneBg2CharacterResource.characterData);
    gMenuGraphicsSubTilemapSceneBg2CharacterResource.characterData = 0;
    MenuGraphics_UploadSubBgTilemap(gMenuGraphicsSubBg0TilemapLoadPrefix, 0);
    if (bg1TilemapVariant != 0) MenuGraphics_UploadSubBgTilemap(&gMenuGraphicsSubTilemapSceneBg1TilemapResource, 1);
    MenuGraphics_UploadSubBgTilemap(&gMenuGraphicsSubTilemapSceneBg2TilemapResource, 2);
    MenuGraphics_UploadSubBgTilemap(&gMenuGraphicsSubTilemapSceneBg3TilemapResource, 3);
    MenuGraphics_UploadSubObjPalette(&gMenuGraphicsSubTilemapSceneObjPaletteResource);
    MenuGraphics_UploadSubObjTextures(&gMenuGraphicsSubTilemapSceneSpriteResource.spriteLoad);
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
    if (entryCountSpriteTier != 0) MenuGraphics_DrawSubSprites(neg, gMenuGraphicsSubTilemapSceneSpriteResource.spriteLoad.lists + (entryCountSpriteTier - 1), 0x80, 0x60, 0, one, neg, 0);
    MenuGraphics_QueueSubOam();
    taskContext->yieldToScheduler(1);
c2:
    if (gMenuGraphicsSubTilemapSceneControl.stopRequested == 0) goto b2;
}
#pragma opt_loop_invariants reset
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset
#undef U
#undef I

#pragma opt_strength_reduction off
void MenuGraphics_ReleaseSubTilemapSceneResources(void)
{
    s32 i;
    MenuGraphics_ReleaseSubBgPalette(&gMenuGraphicsSubTilemapSceneBgPaletteResource, 1);
    MenuGraphics_ReleaseSubBgCharacters(&gMenuGraphicsSubTilemapSceneBg0CharacterResource, 0, 1);
    MenuGraphics_ReleaseSubBgCharacters(&gMenuGraphicsSubTilemapSceneBg2CharacterResource, 2, 1);
    i = 0;
    goto cond;
body:
    MenuGraphics_ReleaseSubBgTilemap(&gMenuGraphicsSubBg0TilemapLoadPrefix[i], i, 1);
    i++;
cond:
    if (i < 4) goto body;
    MenuGraphics_ReleaseSubObjPalette(&gMenuGraphicsSubTilemapSceneObjPaletteResource, 1);
    MenuGraphics_ReleaseSprites(&gMenuGraphicsSubTilemapSceneSpriteResource.spriteLoad, 1);
    ((MenuGraphicsSubBlendTargetView *)0x4001000)->layerDisplayEnableBits = 0x1f;
    gMenuGraphicsSubTilemapSceneControl.stopRequested = 1;
    gMenuGraphicsSubTilemapSceneControl.taskStarted = 0;
    gMenuGraphicsSubTilemapSceneControl.resourcesReady = 0;
    if (gMenuGraphicsSubTilemapSceneControl.animatedPaletteData != 0) {
        Mem_FreeThunk((s32)gMenuGraphicsSubTilemapSceneControl.animatedPaletteData);
        gMenuGraphicsSubTilemapSceneControl.animatedPaletteData = 0;
    }
}
#pragma opt_strength_reduction reset

void MenuGraphics_LoadSubTilemapsTask(MenuGraphicsTaskYieldContextPrefix *task)
{
    MI_CpuFill8(gMenuGraphicsSubBg0TilemapLoadPrefix, 0, sizeof(MenuGraphicsTilemapResource));
    gMenuGraphicsSubBg0TilemapLoadPrefix[0].screenOffset = -1;
    gMenuGraphicsSubBg0TilemapLoadPrefix[0].heapId = 5;
    MI_CpuFill8(&gMenuGraphicsSubTilemapSceneBg2TilemapResource, 0, sizeof(gMenuGraphicsSubTilemapSceneBg2TilemapResource));
    gMenuGraphicsSubBg0TilemapLoadPrefix[2].screenOffset = -1;
    gMenuGraphicsSubBg0TilemapLoadPrefix[2].heapId = 5;
    MI_CpuFill8(&gMenuGraphicsSubTilemapSceneBg3TilemapResource, 0, sizeof(gMenuGraphicsSubTilemapSceneBg3TilemapResource));
    gMenuGraphicsSubBg0TilemapLoadPrefix[3].screenOffset = -1;
    gMenuGraphicsSubBg0TilemapLoadPrefix[3].heapId = 5;
    if (MenuGraphics_GetSavedSubTilemapVariant() == 0) {
        MenuGraphics_BeginResourceLoad(gMenuGraphicsSubBg0TilemapLoadPrefix, 0x15, 2);
        ((volatile MenuGraphicsSubBlendTargetView *)0x4001000)->layerDisplayEnableBits = 1;
    } else {
        MenuGraphics_BeginResourceLoad(gMenuGraphicsSubBg0TilemapLoadPrefix, 0x16, 2);
        ((volatile MenuGraphicsSubBlendTargetView *)0x4001000)->layerDisplayEnableBits = 0x1f;
    }
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsSubTilemapSceneBg2TilemapResource, 0x21, 2);
    MenuGraphics_BeginResourceLoad(&gMenuGraphicsSubTilemapSceneBg3TilemapResource, 0x22, 2);
w1:
    if (MenuGraphics_FinishTilemapLoad(gMenuGraphicsSubBg0TilemapLoadPrefix) == 0 || MenuGraphics_FinishTilemapLoad(&gMenuGraphicsSubTilemapSceneBg2TilemapResource) == 0 || MenuGraphics_FinishTilemapLoad(&gMenuGraphicsSubTilemapSceneBg3TilemapResource) == 0) {
        task->yieldToScheduler(1);
        goto w1;
    }
    MenuGraphics_UpdateSubTilemapSectionMasks();
    MenuGraphics_QueueSubBgTilemap(gMenuGraphicsSubBg0TilemapLoadPrefix, 0);
    MenuGraphics_QueueSubBgTilemap(&gMenuGraphicsSubTilemapSceneBg2TilemapResource, 2);
    MenuGraphics_QueueSubBgTilemap(&gMenuGraphicsSubTilemapSceneBg3TilemapResource, 3);
w2:
    if (MenuGraphics_PollTilemapTransfer(gMenuGraphicsSubBg0TilemapLoadPrefix) == 0 || MenuGraphics_PollTilemapTransfer(&gMenuGraphicsSubTilemapSceneBg2TilemapResource) == 0 || MenuGraphics_PollTilemapTransfer(&gMenuGraphicsSubTilemapSceneBg3TilemapResource) == 0) {
        task->yieldToScheduler(1);
        goto w2;
    }
    gMenuGraphicsSubTilemapLoadComplete.loadComplete = 1;
}

void MenuGraphics_StartSubTilemapLoadTask(void)
{
    MenuGraphics_GetSavedSubTilemapVariant();
    gMenuGraphicsSubTilemapLoadComplete.loadComplete = 0;
    gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationPosition = 0x1c;
    gMenuGraphicsSubPaletteAnimationStateStorage.paletteAnimationStep = -1;
    gMenuGraphicsSubTilemapSceneControl.paletteLowerBoundVisitCount = 0;
    gMenuGraphicsSubTilemapSceneControl.spriteAnimationTick = 0;
    gMenuGraphicsSubTilemapSceneControl.paletteUpdateCount = 0;
    Task_Create(3, (u32)MenuGraphics_LoadSubTilemapsTask, 0x400, 0xbc);
}

s32 MenuGraphics_IsSubTilemapLoadComplete(void)
{
    return gMenuGraphicsSubTilemapLoadComplete.loadComplete;
}

s32 MenuGraphics_IsSubTilemapSceneReady(void)
{
    return gMenuGraphicsSubTilemapSceneControl.resourcesReady;
}
