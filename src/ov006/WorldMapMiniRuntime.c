#include "task.h"
#include "obj_tile_text.h"
#include "auction_data.h"
#include "ui_element.h"
#include "pad.h"
#include "save_data.h"
#include "world_map_mini_graphics.h"

typedef struct WorldMapMiniTaskContext {
    u8 pad[0xc];
    void (*yieldCallback)(s32);
} WorldMapMiniTaskContext;

u8 *gWorldMapMiniRuntimeState;
extern s8 gAuctionSelectedAreaId;

/* Keep the resource names together in their original .data order. */
typedef struct {
    u16 returnSceneSubmode;
    u16 unreferencedStorage;
    u8 miniWorldBackTextureName[16];
    u8 miniWorldGraTextureName[16];
    u8 comFigureTextureName[12];
    u8 aucFoundation4bitTextureName[20];
    u8 aucFoundationTextureName[16];
    u8 comSignalTextureName[12];
    u8 aucSysLayoutName[8];
    u8 miniMapLayoutName[12];
    u8 helpLayoutName[8];
    u8 worldMiniPath[32];
    u8 ssNotRulePalettePath[24];
    u8 ssNotRuleSelPalettePath[28];
    u8 ssRulePalettePath[20];
    u8 ssRuleSelPalettePath[28];
} WorldMapMiniInitializedData;
SYSTEM_DATA_ASSERT_SIZE(WorldMapMiniInitializedData, 0x100);

// linker-alias: gWorldMapMiniReturnSceneSubmodeUnreferencedStorage gWorldMapMiniReturnSceneSubmode 0x2 .data
// linker-alias: gWorldMapMiniMiniWorldBackTextureName gWorldMapMiniReturnSceneSubmode 0x4 .data
// linker-alias: gWorldMapMiniMiniWorldGraTextureName gWorldMapMiniReturnSceneSubmode 0x14 .data
// linker-alias: gWorldMapMiniComFigureTextureName gWorldMapMiniReturnSceneSubmode 0x24 .data
// linker-alias: gWorldMapMiniAucFoundation4bitTextureName gWorldMapMiniReturnSceneSubmode 0x30 .data
// linker-alias: gWorldMapMiniAucFoundationTextureName gWorldMapMiniReturnSceneSubmode 0x44 .data
// linker-alias: gWorldMapMiniComSignalTextureName gWorldMapMiniReturnSceneSubmode 0x54 .data
// linker-alias: gWorldMapMiniAucSysLayoutName gWorldMapMiniReturnSceneSubmode 0x60 .data
// linker-alias: gWorldMapMiniMiniMapLayoutName gWorldMapMiniReturnSceneSubmode 0x68 .data
// linker-alias: gWorldMapMiniHelpLayoutName gWorldMapMiniReturnSceneSubmode 0x74 .data
// linker-alias: gWorldMapMiniWorldMiniPath gWorldMapMiniReturnSceneSubmode 0x7c .data
// linker-alias: gWorldMapMiniSsNotRulePalettePath gWorldMapMiniReturnSceneSubmode 0x9c .data
// linker-alias: gWorldMapMiniSsNotRuleSelPalettePath gWorldMapMiniReturnSceneSubmode 0xb4 .data
// linker-alias: gWorldMapMiniSsRulePalettePath gWorldMapMiniReturnSceneSubmode 0xd0 .data
// linker-alias: gWorldMapMiniSsRuleSelPalettePath gWorldMapMiniReturnSceneSubmode 0xe4 .data
WorldMapMiniInitializedData gWorldMapMiniReturnSceneSubmode = {
    2,
    0,
    "mini_world_back",
    "mini_world_gra",
    "com_figure",
    "auc_foundation_4bit",
    "auc_foundation",
    "com_signal",
    "auc_sys",
    "mini_map",
    "help",
    "worldmap/mini_world_mini.bin",
    "auction/ss_not_rule.plt",
    "auction/ss_not_rule_sel.plt",
    "auction/ss_rule.plt",
    "auction/ss_rule_sel.plt",
};

void WorldMapMini_UpdateEffectTransformsAndSprites(TaskRecord *task);
u8 WorldMapMini_GetAreaAt(s32 x, s32 y);

extern SaveAuctionState *Auction_GetSavedState(void);
extern void MI_CpuFill8(void *destination, u32 fillByte, u32 byteCount);
extern void MenuGraphics_QueueSubBgTilemap(MenuGraphicsTilemapResource *resource, u32 destination);
struct SpriteEntryView;
extern struct SpriteEntryView *WorldMapMini_CreateSpriteEntry(s32 metadataIndex, s32 x, s32 y, s32 priority, u32 groupId);
extern void Msg_GetString(u32 messageId, void *stringOut, void *metadataOut);
extern void *Mem_AllocFromHeap(s32 heapId, s32 byteCount, s32 unused, s32 fromFront);
extern void Mem_Free(void *allocation);

#pragma push
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_strength_reduction off

typedef struct WorldMapMiniHoverRectAccess {
    u8 pad[0x54];
} WorldMapMiniHoverRectAccess;
typedef struct WorldMapMiniAreaMapStateView {
    u8 pad0[0x1c]; u32 mapLayoutId;
    u8 pad1[0x50 - 0x20];
    u8 notRuleResourceSlot, notRuleSelectedResourceSlot, ruleResourceSlot, ruleSelectedResourceSlot;
    struct { s16 x, y; u16 width, height; } areaRectPrefix[1];
    u8 pad2[0x100 - 0x5c];
    s32 areaGroupIndex;
} WorldMapMiniAreaMapStateView;
typedef struct WorldMapMiniAreaMapObjectView {
    u8 pad[0x24];
} WorldMapMiniAreaMapObjectView;

extern UiLayoutHeader *UiElements_BuildFromLayout(void *, u32, s32, WorldMapMiniAreaMapObjectView *);
extern void UiObj_SetRect(WorldMapMiniAreaMapObjectView *, s32, s32, u32, u32);
extern void UiObj_SetDrawPriority(WorldMapMiniAreaMapObjectView *, s32);
extern void *UiElement_FindById(void *, s32);
extern s32 UiElement_GetAssociatedMatchCount(void *);
extern UiElement *UiElement_GetFollowingElement(void *, s32);
extern void UiElement_SetVisibleWithChildren(void *, s32);
extern void UiObj_ShowTree(WorldMapMiniAreaMapObjectView *);
extern s32 WorldMap_IsAreaEntryEnabled(s32);
extern void UiImage_ResetPaletteBank(void *);
extern s32 Auction_GetAssignedBidder(s32);
extern void UiImage_SetPaletteBank(void *, u32);
extern void WorldMapMini_UpdateAreaIndicatorVisuals(s32, WorldMapMiniAreaMapObjectView *);
extern void WorldMapMini_UpdateAreaElementVisuals(s32, WorldMapMiniAreaMapObjectView *, s32);
extern s32 Stub_ReturnZero(WorldMapMiniAreaMapObjectView *, s32);

s32 WorldMapMini_HandleAreaMapMessage(WorldMapMiniAreaMapObjectView *self, u32 *message)
{
    SaveAuctionState *worldData;
    worldData = Auction_GetSavedState();
    switch (message[0]) {
    case 1: {
        void *geometry; /* the layout header, then each following element */
        void *areaElementList;
        s32 areaElementIndex;
        u32 mapLayoutId = ((WorldMapMiniAreaMapStateView *)gWorldMapMiniRuntimeState)->mapLayoutId;
        if (self == 0) {
            geometry = 0;
        } else {
            geometry = UiElements_BuildFromLayout((u8 *)self + 0x24, mapLayoutId, 1, self);
        }
        UiObj_SetRect(self, ((UiLayoutHeader *)geometry)->originX, ((UiLayoutHeader *)geometry)->originY, ((UiLayoutHeader *)geometry)->width, ((UiLayoutHeader *)geometry)->height);
        UiObj_SetDrawPriority(self, 0x64);
        areaElementList = UiElement_FindById((u8 *)self + 0x24, 0);
        areaElementIndex = 0;
        goto c1;
    b1:
        geometry = UiElement_GetFollowingElement(areaElementList, areaElementIndex);
        areaElementIndex++;
        *(s16 *)((u8 *)gWorldMapMiniRuntimeState + areaElementIndex * 8 + 0x54) = ((UiElement *)geometry)->x;
        *(s16 *)((u8 *)gWorldMapMiniRuntimeState + areaElementIndex * 8 + 0x56) = ((UiElement *)geometry)->y;
        *(u16 *)((u8 *)gWorldMapMiniRuntimeState + areaElementIndex * 8 + 0x58) = ((UiElement *)geometry)->widthBits;
        *(u16 *)((u8 *)gWorldMapMiniRuntimeState + areaElementIndex * 8 + 0x5a) = ((UiElement *)geometry)->heightBits;
    c1:
        if (areaElementIndex < UiElement_GetAssociatedMatchCount(areaElementList)) goto b1;
        UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)self + 0x24, 0x14), 0);
        UiObj_ShowTree(self);
        break;
    }
    case 8: {
        s32 areaVisible;
        s32 areaId;
        UiElement *areaElement;
        void *areaElementList;
        s32 i;

        areaElementList = UiElement_FindById((u8 *)self + 0x24, 0);
        i = 0;
        goto c2;
    b2:
        areaVisible = WorldMap_IsAreaEntryEnabled(i + 1) != 0 ? 1 : 0;
        {
            UiElement *areaElement = (UiElement *)UiElement_GetFollowingElement(areaElementList, i);
            UiImage_ResetPaletteBank(areaElement);
            areaElement->visible = areaVisible;
        }
        i++;
    c2:
        if (i < UiElement_GetAssociatedMatchCount(areaElementList)) goto b2;
        if (gWorldMapMiniReturnSceneSubmode.returnSceneSubmode == 2) {
            i = 0;
            goto c3;
        b3:
            {
                areaId = *((s8 *)worldData->groupLineupAreaIds + ((WorldMapMiniAreaMapStateView *)gWorldMapMiniRuntimeState)->areaGroupIndex * 5 + i);
                if (areaId != 0) {
                    u32 paletteBankIndex;
                    areaElement = (UiElement *)UiElement_GetFollowingElement(areaElementList, areaId - 1);
                    if (Auction_GetAssignedBidder(areaId) == 0x20) {
                        if (gAuctionSelectedAreaId == areaId) paletteBankIndex = ((WorldMapMiniAreaMapStateView *)gWorldMapMiniRuntimeState)->ruleSelectedResourceSlot; else paletteBankIndex = ((WorldMapMiniAreaMapStateView *)gWorldMapMiniRuntimeState)->ruleResourceSlot;
                    } else {
                        if (gAuctionSelectedAreaId == areaId) paletteBankIndex = ((WorldMapMiniAreaMapStateView *)gWorldMapMiniRuntimeState)->notRuleSelectedResourceSlot; else paletteBankIndex = ((WorldMapMiniAreaMapStateView *)gWorldMapMiniRuntimeState)->notRuleResourceSlot;
                    }
                    UiImage_SetPaletteBank(areaElement, paletteBankIndex);
                }
            }
            i++;
        c3:
            if (i < 5) goto b3;
            i = 0;
            goto c4;
        b4:
            {
                AuctionAssignmentGroupData *areaGroup = Auction_GetAssignmentGroupData(i);
                if (areaGroup->areaId != 0) {
                    WorldMapMini_UpdateAreaIndicatorVisuals(areaGroup->linkedAreaIds[0], self);
                    WorldMapMini_UpdateAreaIndicatorVisuals(areaGroup->linkedAreaIds[1], self);
                    WorldMapMini_UpdateAreaIndicatorVisuals(areaGroup->linkedAreaIds[2], self);
                    WorldMapMini_UpdateAreaIndicatorVisuals(areaGroup->linkedAreaIds[3], self);
                    WorldMapMini_UpdateAreaIndicatorVisuals(areaGroup->linkedAreaIds[4], self);
                }
            }
            i++;
        c4:
            if (i < 8) goto b4;
        } else {
            s32 groupColorIndex = 0;
            i = 0;
            goto c5;
        b5:
            {
                AuctionAssignmentGroupData *areaGroup = Auction_GetAssignmentGroupData(i);
                if (areaGroup->areaId != 0) {
                    WorldMapMini_UpdateAreaElementVisuals(areaGroup->linkedAreaIds[0], self, groupColorIndex);
                    WorldMapMini_UpdateAreaElementVisuals(areaGroup->linkedAreaIds[1], self, groupColorIndex);
                    WorldMapMini_UpdateAreaElementVisuals(areaGroup->linkedAreaIds[2], self, groupColorIndex);
                    WorldMapMini_UpdateAreaElementVisuals(areaGroup->linkedAreaIds[3], self, groupColorIndex);
                    WorldMapMini_UpdateAreaElementVisuals(areaGroup->linkedAreaIds[4], self, groupColorIndex);
                    groupColorIndex++;
                }
            }
            i++;
        c5:
            if (i < 8) goto b5;
        }
        break;
    }
    default:
        return Stub_ReturnZero(self, 0);
    }
    return 0;
}
#pragma pop

typedef struct WorldMapMiniAreaTextWorldAccess {
    s16 positionX, positionY;
    u8 pad4[8];
    u32 encodedText;
    u8 pad10[0x148 - 0x10];
    u32 f148;
    u8 pad14c[8];
    s32 f154;
    u8 pad158[8];
} WorldMapMiniAreaTextWorldAccess;
typedef struct WorldMapMiniHoverItemAccess {
    s16 x, y, width, height;
} WorldMapMiniHoverItemAccess;
typedef struct WorldMapMiniAreaTextStateAccess {
    u8 pad0[0x54];
    WorldMapMiniHoverItemAccess tab[1];
    u8 pad1[0xfc - 0x5c];
    s16 hoverTextId;
    u8 pad2[0x248 - 0xfe];
    s32 f248, hoverAreaId, previousHoverAreaId, previousSelectedAreaId, f258, hoverSoundPrimed;
    u8 pad3[0x5d0 - 0x260];
    s32 f5d0, f5d4;
} WorldMapMiniAreaTextStateAccess;

extern void Sound_PlayMenuEffect(s32);
extern void TextObject_DestroyById(s32);
extern void Text_InitMessageInput(u32, void *);
extern s32 Text_GetLineWidth(u32, u32);
extern s16 TextObject_CreateWithGlyphUpload(void *);
extern s32 Auction_GetAssignmentGroupIndex(s32);
extern s32 Auction_GetAssignmentGroupFlagMaskOne(s32);

void WorldMapMini_UpdateAreaText(s32 playHoverSound)
{
    WorldMapMiniAreaTextWorldAccess hoverTextParameters;
    WorldMapMiniAreaTextStateAccess *areaTextState;
    WorldMapMiniHoverItemAccess *hoverAreaRect;
    s32 messageWidth;
    s32 assignedBidderId;
    s32 base;
    areaTextState = (WorldMapMiniAreaTextStateAccess *)gWorldMapMiniRuntimeState;
    if (areaTextState->hoverAreaId != areaTextState->previousHoverAreaId) {
        areaTextState->previousHoverAreaId = areaTextState->hoverAreaId;
        if (((WorldMapMiniAreaTextStateAccess *)gWorldMapMiniRuntimeState)->hoverAreaId != 0) {
            if (playHoverSound != 0 && ((WorldMapMiniAreaTextStateAccess *)gWorldMapMiniRuntimeState)->hoverSoundPrimed != 0) {
                Sound_PlayMenuEffect(8);
            }
            ((WorldMapMiniAreaTextStateAccess *)gWorldMapMiniRuntimeState)->hoverSoundPrimed = 1;
            if (((WorldMapMiniAreaTextStateAccess *)gWorldMapMiniRuntimeState)->hoverTextId != -1) {
                TextObject_DestroyById(((WorldMapMiniAreaTextStateAccess *)gWorldMapMiniRuntimeState)->hoverTextId);
            }
            Text_InitMessageInput((u16)(s16)(((WorldMapMiniAreaTextStateAccess *)gWorldMapMiniRuntimeState)->hoverAreaId + 0xfa0), &hoverTextParameters);
            areaTextState = (WorldMapMiniAreaTextStateAccess *)gWorldMapMiniRuntimeState;
            hoverAreaRect = &areaTextState->tab[areaTextState->hoverAreaId];
            hoverTextParameters.f154 = 1;
            messageWidth = Text_GetLineWidth(hoverTextParameters.encodedText, hoverTextParameters.f148);
            hoverTextParameters.positionX = hoverAreaRect->x + hoverAreaRect->width / 2 - 8;
            if (hoverTextParameters.positionX - messageWidth / 2 < 1) {
                hoverTextParameters.positionX = 1;
                hoverTextParameters.f154 = 0;
            }
            if (hoverTextParameters.positionX + messageWidth > 0x100) {
                hoverTextParameters.positionX = 0xff;
                hoverTextParameters.f154 = 2;
            }
            hoverTextParameters.positionY = hoverAreaRect->y + hoverAreaRect->height / 2 - 6;
            if (hoverTextParameters.positionY < 1) {
                hoverTextParameters.positionY = 1;
            } else if (hoverTextParameters.positionY > 0xb0) {
                hoverTextParameters.positionY = 0xb0;
            }
            ((WorldMapMiniAreaTextStateAccess *)gWorldMapMiniRuntimeState)->hoverTextId = TextObject_CreateWithGlyphUpload(&hoverTextParameters);
        } else {
            if (((WorldMapMiniAreaTextStateAccess *)gWorldMapMiniRuntimeState)->hoverTextId != -1) {
                TextObject_DestroyById(((WorldMapMiniAreaTextStateAccess *)gWorldMapMiniRuntimeState)->hoverTextId);
                ((WorldMapMiniAreaTextStateAccess *)gWorldMapMiniRuntimeState)->hoverTextId = -1;
            }
        }
    }
    Auction_GetSavedState();
    assignedBidderId = Auction_GetAssignedBidder(gAuctionSelectedAreaId);
    if (Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(gAuctionSelectedAreaId)) != 0) assignedBidderId = 0x20;
    base = assignedBidderId + 0x2f0 + 0xd000;
    areaTextState = (WorldMapMiniAreaTextStateAccess *)gWorldMapMiniRuntimeState;
    if (areaTextState->f248 == -1) {
        areaTextState->f5d4 = base;
        ((WorldMapMiniAreaTextStateAccess *)gWorldMapMiniRuntimeState)->f5d0 = 1;
        ((WorldMapMiniAreaTextStateAccess *)gWorldMapMiniRuntimeState)->f248 = 0;
    } else if (areaTextState->previousSelectedAreaId != gAuctionSelectedAreaId) {
        areaTextState->f5d4 = base;
        ((WorldMapMiniAreaTextStateAccess *)gWorldMapMiniRuntimeState)->f5d0 = 1;
    }
    ((WorldMapMiniAreaTextStateAccess *)gWorldMapMiniRuntimeState)->previousSelectedAreaId = gAuctionSelectedAreaId;
}

typedef struct WorldMapMiniGraphicsStateView {
    u8 pad0[0x448];
    WorldMapMiniGraphicsResources graphics;
} WorldMapMiniGraphicsStateView;

#define MINI_GRAPHICS (((WorldMapMiniGraphicsStateView *)gWorldMapMiniRuntimeState)->graphics)

extern void MenuGraphics_BeginResourceLoad(void *, s32, s32);

void WorldMapMini_BeginSubBgGraphicsLoad(s32 tilemapHeapId)
{
    MenuGraphicsPaletteResource *palette;
    MenuGraphicsCharacterResource *characters;
    MenuGraphicsTilemapResource *tilemapLoad;

    palette = &MINI_GRAPHICS.bgPalette;
    MI_CpuFill8(palette, 0, sizeof(*palette));
    palette->paletteOffset = -1;
    palette->heapId = 5;
    characters = &MINI_GRAPHICS.bgCharacters;
    MI_CpuFill8(characters, 0, sizeof(*characters));
    characters->characterOffset = -1;
    tilemapLoad = &MINI_GRAPHICS.bg0Tilemap;
    MI_CpuFill8(tilemapLoad, 0, sizeof(*tilemapLoad));
    tilemapLoad->screenOffset = -1;
    tilemapLoad->heapId = 5;
    MINI_GRAPHICS.bg0Tilemap.useHeapId = 1;
    MINI_GRAPHICS.bg0Tilemap.heapId = tilemapHeapId;
    tilemapLoad = &MINI_GRAPHICS.bg2DetailTilemap;
    MI_CpuFill8(tilemapLoad, 0, sizeof(*tilemapLoad));
    tilemapLoad->screenOffset = -1;
    tilemapLoad->heapId = 5;
    MINI_GRAPHICS.bg2DetailTilemap.useHeapId = 1;
    MINI_GRAPHICS.bg2DetailTilemap.heapId = tilemapHeapId;
    tilemapLoad = &MINI_GRAPHICS.bg2ValueTilemap;
    MI_CpuFill8(tilemapLoad, 0, sizeof(*tilemapLoad));
    tilemapLoad->screenOffset = -1;
    tilemapLoad->heapId = 5;
    MINI_GRAPHICS.bg2ValueTilemap.useHeapId = 1;
    MINI_GRAPHICS.bg2ValueTilemap.heapId = tilemapHeapId;
    tilemapLoad = &MINI_GRAPHICS.bg0TilemapEntry53;
    MI_CpuFill8(tilemapLoad, 0, sizeof(*tilemapLoad));
    tilemapLoad->screenOffset = -1;
    tilemapLoad->heapId = 5;
    MINI_GRAPHICS.bg0TilemapEntry53.useHeapId = 1;
    MINI_GRAPHICS.bg0TilemapEntry53.heapId = tilemapHeapId;
    MenuGraphics_BeginResourceLoad(&MINI_GRAPHICS.bgPalette, 0x50, 2);
    MenuGraphics_BeginResourceLoad(&MINI_GRAPHICS.bgCharacters, 0x4f, 2);
    MenuGraphics_BeginResourceLoad(&MINI_GRAPHICS.bg0Tilemap, 0x54, 2);
    MenuGraphics_BeginResourceLoad(&MINI_GRAPHICS.bg2DetailTilemap, 0x55, 2);
    MenuGraphics_BeginResourceLoad(&MINI_GRAPHICS.bg2ValueTilemap, 0x56, 2);
    MenuGraphics_BeginResourceLoad(&MINI_GRAPHICS.bg0TilemapEntry53, 0x53, 2);
}

extern void MenuGraphics_QueueSubBgPalette(MenuGraphicsPaletteResource *);
extern void MenuGraphics_QueueSubBgCharacters(MenuGraphicsCharacterResource *, u32);
extern s32 MenuGraphics_PollPaletteTransfer(MenuGraphicsPaletteResource *);
extern s32 MenuGraphics_PollCharacterTransfer(MenuGraphicsCharacterResource *);
extern s32 MenuGraphics_PollTilemapTransfer(MenuGraphicsTilemapResource *);

void WorldMapMini_QueueSubBgGraphicsAndWait(WorldMapMiniTaskContext *task)
{
    MenuGraphics_QueueSubBgPalette(&MINI_GRAPHICS.bgPalette);
    MenuGraphics_QueueSubBgCharacters(&MINI_GRAPHICS.bgCharacters, 0);
    MenuGraphics_QueueSubBgTilemap(&MINI_GRAPHICS.bg0Tilemap, 0);
    MenuGraphics_QueueSubBgTilemap(&MINI_GRAPHICS.bg2DetailTilemap, 2);
w:
    if (MenuGraphics_PollPaletteTransfer(&MINI_GRAPHICS.bgPalette) == 0
        || MenuGraphics_PollCharacterTransfer(&MINI_GRAPHICS.bgCharacters) == 0
        || MenuGraphics_PollTilemapTransfer(&MINI_GRAPHICS.bg0Tilemap) == 0
        || MenuGraphics_PollTilemapTransfer(&MINI_GRAPHICS.bg2DetailTilemap) == 0) {
        task->yieldCallback(1);
        goto w;
    }
}

#pragma push
typedef struct WorldMapMiniSpriteDisableStateAccess {
    u8 pad[0x264];
} WorldMapMiniSpriteDisableStateAccess;


#pragma opt_strength_reduction off
void WorldMapMini_DisableSpriteEntriesByKey(s32 groupId)
{
    s32 i = 0;
    goto cond;
body:
    {
        s32 entryByteOffset = i * 10;
        u8 *entryBase = i * 10 + (u8 *)gWorldMapMiniRuntimeState;
        i++;
        if (groupId == *(s16 *)((u8 *)gWorldMapMiniRuntimeState + entryByteOffset + 0x26c)) {
            *(s8 *)(entryBase + 0x264) = 0;
        }
    }
cond:
    if (i < 0x30) goto body;
}
#pragma opt_strength_reduction reset
#pragma pop

#pragma push
typedef struct WorldMapMiniDetailTextStateAccess {
    u8 pad0[0x57c];
    u32 detailTextIds[16];
    s32 detailTextCount;
} WorldMapMiniDetailTextStateAccess;

extern void Obj_DestroyById(void *);

#pragma opt_strength_reduction off
void WorldMapMini_DestroyDetailTextObjects(void)
{
    s32 detailTextIndex = 0;
    WorldMapMiniDetailTextStateAccess *detailTextState;
    goto cond;
body:
    Obj_DestroyById(&detailTextState->detailTextIds[detailTextIndex]);
    detailTextIndex++;
cond:
    detailTextState = (WorldMapMiniDetailTextStateAccess *)gWorldMapMiniRuntimeState;
    if (detailTextIndex < detailTextState->detailTextCount) goto body;
    detailTextState->detailTextCount = 0;
}
#pragma opt_strength_reduction reset
#pragma pop

#pragma push
#pragma opt_strength_reduction off
void WorldMapMini_SetDetailRowPalette(u16 *tilemap, s32 detailRowIndex, u32 paletteBank)
{
    s32 tileColumn;
    s32 tileRow = 0;
    tilemap += detailRowIndex * 0x80 + 0xc1;
    goto ocond;
obody:
    tileColumn = 0;
    goto icond;
ibody:
    tilemap[tileColumn] &= 0xfff;
    tilemap[tileColumn] |= paletteBank << 12;
    tileColumn++;
icond:
    if (tileColumn < 0x1f) goto ibody;
    tilemap += 0x20;
    tileRow++;
ocond:
    if (tileRow < 4) goto obody;
}
#pragma opt_strength_reduction reset
#pragma pop

#pragma push
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_common_subs off

typedef struct WorldMapMiniDetailPaletteStateAccess {
    u8 pad0[0x100];
    s32 assignmentGroupIndex;
    u8 pad104[0x448 - 0x104];
    WorldMapMiniGraphicsResources graphics;
} WorldMapMiniDetailPaletteStateAccess;

extern u32 Auction_TestMappedAssignmentGroupFlag(u32 groupOrAssignmentSelector);

void WorldMapMini_UpdateDetailRowPalettes(void)
{
    //DECL
    u16 *tilemap;
    s32 assignmentAreaIndex;
    s32 assignmentGroupFlagMaskOne;
    s32 detailRowIndex;
    s32 paletteBank;
    SaveAuctionState *savedAuctionState;
    s32 mappedAssignmentGroupFlag;
    s32 areaId;
    //ENDDECL
    savedAuctionState = Auction_GetSavedState();
    assignmentAreaIndex = detailRowIndex = 0;
    tilemap = (u16 *)((WorldMapMiniDetailPaletteStateAccess *)gWorldMapMiniRuntimeState)->graphics.bg0Tilemap.tilemapData;
    goto cond;
body:
    areaId = *((s8 *)savedAuctionState->groupLineupAreaIds + ((WorldMapMiniDetailPaletteStateAccess *)gWorldMapMiniRuntimeState)->assignmentGroupIndex * 5 + assignmentAreaIndex);
    if (areaId != 0) {
        paletteBank = 8;
        assignmentGroupFlagMaskOne = Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(areaId));
        mappedAssignmentGroupFlag = Auction_TestMappedAssignmentGroupFlag(areaId);
        if (assignmentGroupFlagMaskOne == 0 || mappedAssignmentGroupFlag != 0) {
            if (Auction_GetAssignedBidder(areaId) == 0x20) {
                paletteBank = 9;
            }
        }
        WorldMapMini_SetDetailRowPalette(tilemap, detailRowIndex, paletteBank);
        detailRowIndex++;
    }
    assignmentAreaIndex++;
cond:
    if (assignmentAreaIndex < 5) goto body;
}

#pragma opt_lifetimes reset
#pragma opt_propagation reset
#pragma opt_common_subs reset
#pragma pop

void WorldMapMini_AddScaledValueSprites(s32 detailValue, s32 detailRowIndex, u8 *groupRecordBytes, u32 mode)
{
    s32 x;
    s32 y;
    if (detailValue == 0) {
        return;
    }
    x = detailValue * 0xd8 / 100;
    y = detailRowIndex * 32 + 0x36;
    WorldMapMini_CreateSpriteEntry(7, x + 0x14, y, 0, 1);
    switch (mode) {
    case 0:
        if (groupRecordBytes[0x12] != 0) {
            WorldMapMini_CreateSpriteEntry(groupRecordBytes[0x12], x + 0x14, y - 10, 0, 1);
        }
        break;
    case 1:
        if (groupRecordBytes[0x13] != 0) {
            WorldMapMini_CreateSpriteEntry(groupRecordBytes[0x13], x + 0x14, y - 10, 0, 1);
        }
        break;
    case 2:
        if (groupRecordBytes[0x14] != 0) {
            WorldMapMini_CreateSpriteEntry(groupRecordBytes[0x14], x + 0x14, y - 10, 0, 1);
        }
        break;
    case 3:
        if (groupRecordBytes[0x15] != 0) {
            WorldMapMini_CreateSpriteEntry(groupRecordBytes[0x15], x + 0x14, y - 10, 0, 1);
        }
        break;
    case 4:
        if (groupRecordBytes[0x16] != 0) {
            WorldMapMini_CreateSpriteEntry(groupRecordBytes[0x16], x + 0x14, y - 10, 0, 1);
        }
        break;
    case 5:
        if (groupRecordBytes[0x17] != 0) {
            WorldMapMini_CreateSpriteEntry(groupRecordBytes[0x17], x + 0x14, y - 10, 0, 1);
        }
        break;
    case 6:
        if (groupRecordBytes[0x18] != 0) {
            WorldMapMini_CreateSpriteEntry(groupRecordBytes[0x18], x + 0x14, y - 10, 0, 1);
        }
        break;
    case 7:
        if (groupRecordBytes[0x19] != 0) {
            WorldMapMini_CreateSpriteEntry(groupRecordBytes[0x19], x + 0x14, y - 10, 0, 1);
        }
        break;
    }
}

typedef struct WorldMapMiniDetailValueStateAccess {
    u8 pad0[0x100];
    s32 assignmentGroupIndex;
} WorldMapMiniDetailValueStateAccess;


void WorldMapMini_BuildDetailValueSprites(void)
{
    SaveAuctionState *savedState = Auction_GetSavedState();
    SaveAuctionState *base = (SaveAuctionState *)((u8 *)savedState + ((WorldMapMiniDetailValueStateAccess *)gWorldMapMiniRuntimeState)->assignmentGroupIndex * 5);
    s32 j;
    s32 k;
    j = k = 0;
    goto cond;
body:
    if (base->groupLineupAreaIds[0][j] != 0) {
        AuctionGroupRecord *auctionGroup = Auction_GetGroupRecord(base->groupLineupAreaIds[0][j]);
        WorldMapMini_AddScaledValueSprites(auctionGroup->detailValues[0], k, (u8 *)auctionGroup, 0);
        WorldMapMini_AddScaledValueSprites(auctionGroup->detailValues[1], k, (u8 *)auctionGroup, 1);
        WorldMapMini_AddScaledValueSprites(auctionGroup->detailValues[2], k, (u8 *)auctionGroup, 2);
        WorldMapMini_AddScaledValueSprites(auctionGroup->detailValues[3], k, (u8 *)auctionGroup, 3);
        WorldMapMini_AddScaledValueSprites(auctionGroup->detailValues[4], k, (u8 *)auctionGroup, 4);
        WorldMapMini_AddScaledValueSprites(auctionGroup->detailValues[5], k, (u8 *)auctionGroup, 5);
        WorldMapMini_AddScaledValueSprites(auctionGroup->detailValues[6], k, (u8 *)auctionGroup, 6);
        WorldMapMini_AddScaledValueSprites(auctionGroup->detailValues[7], k, (u8 *)auctionGroup, 7);
        k++;
    }
    j++;
cond:
    if (j < 5) goto body;
}

void WorldMapMini_WriteTwoDigitTiles(u16 *tilemap, s32 tileX, s32 tileY, s32 value)
{
    s32 i;
    s32 tensDigit;
    s32 onesDigit;
    u16 *tileCursor;
    i = tileX + tileY * 32;
    tileCursor = tilemap + i;
    tensDigit = value / 10;
    *tileCursor = (tensDigit + 0x2c0) | 0x5000;
    onesDigit = value % 10;
    tileCursor[1] = (onesDigit + 0x2c0) | 0x5000;
    tileCursor[32] = (tensDigit + 0x2e0) | 0x5000;
    tileCursor[33] = (onesDigit + 0x2e0) | 0x5000;
}

extern u32 Text_ResolveSubstitution(u32, u32 *);

u32 WorldMapMini_CreateTileText(u32 messageId, s32 tileX, s32 tileY)
{
    ObjTileTextCreateInfo parameters;
    MI_CpuFill8(&parameters, 0, sizeof(parameters));
    parameters.bgIndex = 1;
    parameters.fontPaletteEntryIndex = 0;
    parameters.positionX = tileX << 3;
    parameters.positionY = tileY << 3;
    parameters.width = 0;
    parameters.height = 0;
    if (messageId == 1) {
        parameters.encodedText = (u8 *)Text_ResolveSubstitution(messageId, 0);
    } else {
        Msg_GetString((u16)messageId, &parameters.encodedText, &parameters.textMetadata);
        parameters.messageId = messageId;
    }
    parameters.glyphAdvanceReduction = 0;
    parameters.unused_0d = 0;
    parameters.fontPaletteEntryIndex = 0;
    parameters.bgIndex = 1;
    return Obj_CreateTileText(&parameters);
}

void WorldMapMini_Write2x3TilePattern(u16 *tilemap, s32 tileX, s32 tileY, s32 kind)
{
    u32 tileBase, paletteBits;
    u16 *tileCursor;
    switch (kind) {
    case 0:
        tileBase = 0x229;
        paletteBits = 0x3000;
        break;
    case 1:
        tileBase = 0x22c;
        paletteBits = 0x3000;
        break;
    default:
        tileBase = 0;
    }
    tileCursor = tilemap + (tileX + tileY * 0x20);
    if (tileBase != 0) {
        tileCursor[0] = tileBase | paletteBits;
        tileCursor[1] = (tileBase + 1) | paletteBits;
        tileCursor[2] = (tileBase + 2) | paletteBits;
        tileCursor[0x20] = (tileBase + 0x20) | paletteBits;
        tileCursor[0x21] = (tileBase + 0x21) | paletteBits;
        tileCursor[0x22] = (tileBase + 0x22) | paletteBits;
    } else {
        tileCursor[0] = 0;
        tileCursor[1] = 0;
        tileCursor[2] = 0;
        tileCursor[0x20] = 0;
        tileCursor[0x21] = 0;
        tileCursor[0x22] = 0;
    }
}


u32 WorldMapMini_CreateTileTextWithCenterFlag(u32 messageId, s32 x, s32 y, u32 centerFlag)
{
    ObjTileTextCreateInfo parameters;
    MI_CpuFill8(&parameters, 0, sizeof(parameters));
    parameters.bgIndex = 1;
    parameters.fontPaletteEntryIndex = 0;
    parameters.positionX = x << 3;
    parameters.positionY = y << 3;
    parameters.width = 0;
    parameters.height = 0;
    parameters.centerHorizontally = centerFlag;
    if (messageId == 1) { parameters.encodedText = (u8 *)Text_ResolveSubstitution(messageId, 0); } else { Msg_GetString((u16)messageId, &parameters.encodedText, &parameters.textMetadata); parameters.messageId = messageId; }
    parameters.glyphAdvanceReduction = 0;
    parameters.unused_0d = 0;
    parameters.fontPaletteEntryIndex = 0;
    parameters.bgIndex = 1;
    return Obj_CreateTileText(&parameters);
}

void WorldMapMini_CopyDetailRowTemplateTiles(vu16 *tilemap, s32 rowIndex)
{
    s32 j;
    s32 i;
    u16 *templateRow;
    templateRow = (u16 *)tilemap + 0xc1;
    tilemap = tilemap + ((rowIndex << 7) + 0xc1);
    i = 0;
    goto c1;
b1:
    j = 0;
    goto c2;
b2:
    {
        u16 previousCell = tilemap[j];
        u16 cell = templateRow[j];
        tilemap[j] = previousCell & 0x8000;
        tilemap[j] = tilemap[j] | (u16)(cell & 0xfff);
    }
    j++;
c2:
    if (j < 0x1f) goto b2;
    tilemap += 0x20;
    templateRow += 0x20;
    i++;
c1:
    if (i < 4) goto b1;
}

void WorldMapMini_FillDetailRowFromTemplateCell(u16 *tilemap, s32 rowIndex)
{
    s32 j, i, z;
    u16 *templateCell;
    templateCell = tilemap + 0xa1;
    tilemap = tilemap + (rowIndex * 0x80 + 0xc1);
    i = 0;
    z = i;
    goto c1;
b1:
    j = z;
    goto c2;
b2:
    tilemap[j] = *templateCell;
    j++;
c2:
    if (j < 0x1f) goto b2;
    tilemap += 0x20;
    i++;
c1:
    if (i < 4) goto b1;
}

#pragma push
#pragma opt_common_subs off

void WorldMapMini_Write2x2TilePattern(u16 *tilemap, s32 tileX, s32 tileY, s32 patternIndex, u32 paletteBank)
{
    s32 tileBase;
    u16 *tileCursor;
    tileBase = patternIndex * 4 + 0x300;
    tileCursor = tilemap + (tileX + tileY * 0x20);
    tilemap[tileX + tileY * 0x20] = tileBase | (paletteBank << 12);
    tileCursor[1] = (tileBase + 1) | (paletteBank << 12);
    tileCursor[0x20] = (tileBase + 2) | (paletteBank << 12);
    tileCursor[0x21] = (tileBase + 3) | (paletteBank << 12);
}
#pragma pop

#pragma push
typedef struct WorldMapMiniDetailStateView {
    u8 pad0[0x100];
    s32 areaGroupIndex;
    u8 pad104[0x448 - 0x104];
    WorldMapMiniGraphicsResources graphics;
    u32 detailTextIds[16];
    s32 detailTextCount;
    u8 characterBackupStorage[0x5cc - 0x5c0];
    s8 itemIconPaletteBanks[8];
} WorldMapMiniDetailStateView;


extern s32 SaveData_GetByteVariable(s32);
extern void MenuGraphics_QueueSubBgTilemapUpdate(MenuGraphicsTilemapResource *, u32);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
void WorldMapMini_RebuildDetailContent(s32 detailViewMode)
{
    s32 baseTilemapData;
    s32 v;
    s32 assignmentGroupFlagMaskOne;
    u16 *detailTilemap;
    SaveAuctionState *worldData;
    s32 i;
    s32 rowTileOffset;
    s32 clearPatternSelector;
    MenuGraphicsTilemapResource *tilemapResource;
    s32 selectedAreaMappedGroupFlag;

    worldData = Auction_GetSavedState();
    selectedAreaMappedGroupFlag = Auction_TestMappedAssignmentGroupFlag(SaveData_GetByteVariable(0x16));
    WorldMapMini_DisableSpriteEntriesByKey(1);
    WorldMapMini_DestroyDetailTextObjects();
    baseTilemapData = (s32)((WorldMapMiniDetailStateView *)gWorldMapMiniRuntimeState)->graphics.bg0Tilemap.tilemapData;
    if (detailViewMode == 0) {
        tilemapResource = &((WorldMapMiniDetailStateView *)gWorldMapMiniRuntimeState)->graphics.bg2DetailTilemap;
    } else {
        WorldMapMini_BuildDetailValueSprites();
        tilemapResource = &((WorldMapMiniDetailStateView *)gWorldMapMiniRuntimeState)->graphics.bg2ValueTilemap;
    }
    {
        u16 typeByte3Total;
        u16 typeByte2Total;
        u16 typeByte1Total;
        typeByte3Total = 0;
        typeByte2Total = typeByte3Total;
        typeByte1Total = typeByte3Total;
        i = typeByte3Total;
        detailTilemap = (u16 *)tilemapResource->tilemapData;
        goto c0;
    b0:
        {
            AuctionGroupRecord *groupRecord;
            if (((s8 *)worldData->groupLineupAreaIds + ((WorldMapMiniDetailStateView *)gWorldMapMiniRuntimeState)->areaGroupIndex * 5)[i] == 0) goto d0;
            groupRecord = Auction_GetGroupRecord(((s8 *)worldData->groupLineupAreaIds + ((WorldMapMiniDetailStateView *)gWorldMapMiniRuntimeState)->areaGroupIndex * 5)[i]);
            typeByte3Total = (u16)(typeByte3Total + groupRecord->typeBytes[3]);
            typeByte2Total = (u16)(typeByte2Total + groupRecord->typeBytes[2]);
            typeByte1Total = (u16)(typeByte1Total + groupRecord->typeBytes[1]);
        }
        i++;
    c0:
        if (i < 5) goto b0;
    d0:
        WorldMapMini_WriteTwoDigitTiles(detailTilemap, 0x10, 3, typeByte3Total);
        WorldMapMini_WriteTwoDigitTiles(detailTilemap, 0x16, 3, typeByte2Total);
        WorldMapMini_WriteTwoDigitTiles(detailTilemap, 0x1c, 3, typeByte1Total);
    }
    assignmentGroupFlagMaskOne = Auction_GetAssignmentGroupFlagMaskOne(((WorldMapMiniDetailStateView *)gWorldMapMiniRuntimeState)->areaGroupIndex);
    {
        u32 textId = WorldMapMini_CreateTileText(0x3e91, 2, 3);
        ((WorldMapMiniDetailStateView *)gWorldMapMiniRuntimeState)->detailTextIds[((WorldMapMiniDetailStateView *)gWorldMapMiniRuntimeState)->detailTextCount++] = textId;
    }
    i = 1;
    goto c1;
b1:
    WorldMapMini_CopyDetailRowTemplateTiles((u16 *)baseTilemapData, i);
    i++;
c1:
    if (i < 4) goto b1;
    i = 0;
    goto c2;
b2:
    if (((s8 *)worldData->groupLineupAreaIds + ((WorldMapMiniDetailStateView *)gWorldMapMiniRuntimeState)->areaGroupIndex * 5)[i] == 0) goto c3;
    i++;
c2:
    if (i < 5) goto b2;
    goto c3;
b3:
    WorldMapMini_FillDetailRowFromTemplateCell((u16 *)baseTilemapData, i);
    i++;
c3:
    if (i < 4) goto b3;
    i = 0;
    if (assignmentGroupFlagMaskOne == 0) {
        goto c4;
    b4:
        *(u16 *)((u8 *)detailTilemap + ((i + 0xa2) << 1)) = (i + 0x210) | 0x5000;
        *(u16 *)((u8 *)detailTilemap + ((i + 0xc2) << 1)) = (i + 0x230) | 0x5000;
        i++;
    c4:
        if (i < 8) goto b4;
        i = 0;
        goto c5;
    b5:
        *(u16 *)((u8 *)detailTilemap + ((i + 0xb1) << 1)) = (i + 0x258) | 0x5000;
        *(u16 *)((u8 *)detailTilemap + ((i + 0xd1) << 1)) = (i + 0x278) | 0x5000;
        i++;
    c5:
        if (i < 8) goto b5;
    } else {
        goto c6;
    b6:
        *(u16 *)((u8 *)detailTilemap + ((i + 0xa2) << 1)) = (i + 0x250) | 0x5000;
        *(u16 *)((u8 *)detailTilemap + ((i + 0xc2) << 1)) = (i + 0x270) | 0x5000;
        i++;
    c6:
        if (i < 8) goto b6;
        i = 0;
        goto c7;
    b7:
        *(u16 *)((u8 *)detailTilemap + ((i + 0xb1) << 1)) = (i + 0x218) | 0x5000;
        *(u16 *)((u8 *)detailTilemap + ((i + 0xd1) << 1)) = (i + 0x238) | 0x5000;
        i++;
    c7:
        if (i < 8) goto b7;
    }
    WorldMapMini_UpdateDetailRowPalettes();
    clearPatternSelector = -1;
    i = 0;
    goto c8;
b8:
    v = ((s8 *)worldData->groupLineupAreaIds + ((WorldMapMiniDetailStateView *)gWorldMapMiniRuntimeState)->areaGroupIndex * 5)[i];
    if (v == 0) goto d8;
    {
        s32 labelTileX;
        u32 x;
        u32 labelMessageId;
        if (assignmentGroupFlagMaskOne == 0) {
            x = v + 0xfa0;
            labelTileX = 3;
        } else {
            x = worldData->areaLotItemIds[v] + 0x2af8;
            labelTileX = 5;
        }
        labelMessageId = x;
        rowTileOffset = i * 4;
        x = (u32)gWorldMapMiniRuntimeState;
        ((WorldMapMiniDetailStateView *)x)->detailTextIds[((WorldMapMiniDetailStateView *)x)->detailTextCount] = WorldMapMini_CreateTileText(labelMessageId, labelTileX, rowTileOffset + 7);
        ((WorldMapMiniDetailStateView *)gWorldMapMiniRuntimeState)->detailTextCount++;
    }
    baseTilemapData = Auction_GetAssignedBidder(v);
    if (baseTilemapData == 0x20 || (assignmentGroupFlagMaskOne != 0 && Auction_TestMappedAssignmentGroupFlag(v) == 0 && (u32)(worldData->flagBytes[0] << 31) >> 31)) {
        baseTilemapData = 0x32e8;
        WorldMapMini_Write2x3TilePattern(detailTilemap, 0, rowTileOffset + 7, 0);
    } else {
        baseTilemapData = baseTilemapData + 0x32c8;
        WorldMapMini_Write2x3TilePattern(detailTilemap, 0, rowTileOffset + 7, clearPatternSelector);
    }
    if (assignmentGroupFlagMaskOne != 0) {
        v = i * 4;
        WorldMapMini_Write2x3TilePattern(detailTilemap, 0, v + 7, 0);
        WorldMapMini_Write2x2TilePattern(detailTilemap, 3, v + 7, i, ((WorldMapMiniDetailStateView *)gWorldMapMiniRuntimeState)->itemIconPaletteBanks[i]);
    }
    if (detailViewMode == 0) {
        if ((u32)(worldData->flagBytes[0] << 31) >> 31 && assignmentGroupFlagMaskOne != 0) {
            if (selectedAreaMappedGroupFlag == 0) baseTilemapData = 0x3ea2;
        }
        { WorldMapMiniDetailStateView *rowTextState = (WorldMapMiniDetailStateView *)gWorldMapMiniRuntimeState; rowTextState->detailTextIds[rowTextState->detailTextCount] = WorldMapMini_CreateTileTextWithCenterFlag(baseTilemapData, 0x13, rowTileOffset + 7, 0); }
        ((WorldMapMiniDetailStateView *)gWorldMapMiniRuntimeState)->detailTextCount++;
    }
    i++;
c8:
    if (i < 5) goto b8;
d8:
    v = 0;
    baseTilemapData = -1;
    goto c9;
b9:
    WorldMapMini_Write2x3TilePattern(detailTilemap, v, i * 4 + 7, baseTilemapData);
    i++;
c9:
    if (i < 4) goto b9;
    baseTilemapData = 0;
    v = SaveData_GetByteVariable(0x16);
    switch (v) {
    case 2:
        baseTilemapData = 0x3ea3;
        break;
    case 5:
        baseTilemapData = 0x3ea4;
        break;
    case 9:
        baseTilemapData = 0x3ea5;
        break;
    case 10:
        baseTilemapData = 0x3ea6;
        break;
    case 0x11:
        baseTilemapData = 0x3ea7;
        break;
    }
    if (baseTilemapData != 0) {
        { WorldMapMiniDetailStateView *headingTextState = (WorldMapMiniDetailStateView *)gWorldMapMiniRuntimeState; headingTextState->detailTextIds[headingTextState->detailTextCount] = WorldMapMini_CreateTileTextWithCenterFlag(baseTilemapData, 0, 0, 1); }
        ((WorldMapMiniDetailStateView *)gWorldMapMiniRuntimeState)->detailTextCount++;
    }
    if (tilemapResource->tilemapByteCount == 0) {
        MenuGraphics_QueueSubBgTilemap(tilemapResource, 2);
    } else {
        MenuGraphics_QueueSubBgTilemapUpdate(tilemapResource, 2);
    }
    if (((WorldMapMiniDetailStateView *)gWorldMapMiniRuntimeState)->graphics.bg0Tilemap.tilemapByteCount == 0) {
        MenuGraphics_QueueSubBgTilemap(&((WorldMapMiniDetailStateView *)gWorldMapMiniRuntimeState)->graphics.bg0Tilemap, 0);
    } else {
        MenuGraphics_QueueSubBgTilemapUpdate(&((WorldMapMiniDetailStateView *)gWorldMapMiniRuntimeState)->graphics.bg0Tilemap, 0);
    }
}
#pragma pop

extern s32 MenuGraphics_FinishResourceLoad(MenuGraphicsPaletteResource *);
extern s32 MenuGraphics_FinishCharacterLoad(MenuGraphicsCharacterResource *);
extern s32 MenuGraphics_FinishTilemapLoad(MenuGraphicsTilemapResource *);

void WorldMapMini_WaitForSubBgGraphicsLoad(WorldMapMiniTaskContext *task)
{
    s32 one = 1;
    for (;;) {
        if (MenuGraphics_FinishResourceLoad(&MINI_GRAPHICS.bgPalette) != 0
            && MenuGraphics_FinishCharacterLoad(&MINI_GRAPHICS.bgCharacters) != 0
            && MenuGraphics_FinishTilemapLoad(&MINI_GRAPHICS.bg0Tilemap) != 0
            && MenuGraphics_FinishTilemapLoad(&MINI_GRAPHICS.bg2DetailTilemap) != 0
            && MenuGraphics_FinishTilemapLoad(&MINI_GRAPHICS.bg2ValueTilemap) != 0
            && MenuGraphics_FinishTilemapLoad(&MINI_GRAPHICS.bg0TilemapEntry53) != 0) {
            return;
        }
        task->yieldCallback(one);
    }
}

#pragma push
typedef struct WorldMapMiniItemIconStateAccess {
    u8 pad0[0x100];
    s32 assignmentGroupIndex;
    u8 pad104[0x448 - 0x104];
    WorldMapMiniGraphicsResources graphics;
    u8 pad57c[0x5cc - 0x57c];
    u8 itemIconPaletteBanks[8];
} WorldMapMiniItemIconStateAccess;

extern s32 ItemIcon_StartTextureRead(void *, u32);
extern s32 ItemIcon_PollLoads(void);
extern void Graphics_ConvertIndexedImageToTiles(void *, void *, s32, s32, s32, s32, s32);
extern void memcpy(void *, void *, s32);

#pragma opt_strength_reduction off
void WorldMapMini_LoadDetailItemIconTiles(WorldMapMiniTaskContext *task)
{
    u8 itemIconPixels[0x80];
    s32 assignmentAreaIndex;
    s32 r;
    s32 iconTileIndex;
    SaveAuctionState *savedAuctionState;
    u8 *itemIconTileBuffer;
    savedAuctionState = Auction_GetSavedState();
    if (Auction_GetAssignmentGroupFlagMaskOne(((WorldMapMiniItemIconStateAccess *)gWorldMapMiniRuntimeState)->assignmentGroupIndex) == 0) return;
    itemIconTileBuffer = Mem_AllocFromHeap(6, 0x200, 3, 1);
    iconTileIndex = 0;
    assignmentAreaIndex = 0;
    goto cond;
body:
    {
        s32 areaId = ((s8 *)savedAuctionState->groupLineupAreaIds + ((WorldMapMiniItemIconStateAccess *)gWorldMapMiniRuntimeState)->assignmentGroupIndex * 5)[assignmentAreaIndex];
        if (areaId == 0) goto done;
        r = ItemIcon_StartTextureRead(itemIconPixels, savedAuctionState->areaLotItemIds[areaId]);
    w:
        if (ItemIcon_PollLoads() == 0) { task->yieldCallback(1); goto w; }
        ((WorldMapMiniItemIconStateAccess *)gWorldMapMiniRuntimeState)->itemIconPaletteBanks[iconTileIndex] = r + 13;
        r = 0;
        Graphics_ConvertIndexedImageToTiles(itemIconTileBuffer + iconTileIndex * 0x80, itemIconPixels, r, 3, 16, 16, r);
        iconTileIndex++;
        assignmentAreaIndex++;
    }
cond:
    if (assignmentAreaIndex < 5) goto body;
done:
    memcpy(((WorldMapMiniItemIconStateAccess *)gWorldMapMiniRuntimeState)->graphics.bgCharacters.characterData + 0x6000, itemIconTileBuffer, 0x200);
    Mem_Free(itemIconTileBuffer);
}
#pragma opt_strength_reduction reset
#pragma pop

typedef struct WorldMapMiniFileEntryView {
    u8 pad[0x10];
    s32 dataAddress;
} WorldMapMiniFileEntryView;

typedef struct WorldMapMiniInitStateView {
    TaskRecord *uiUpdateTask;
    TaskRecord *uiDrawTask;
    TaskRecord *deferredSourceFreeTask;
    TaskRecord *projectionTask;
    TaskRecord *efxUpdateTask;
    TaskRecord *submitFrameCommandsTask;
    s32 systemLayoutId, mapLayoutId;
    s32 baseWindowId, areaMapWindowId, foundation4bitTextureId;
    u8 *cursorEffect;
    s32 notRuleFileDataAddress, notRuleFileBytes, notRuleSelectedFileDataAddress, notRuleSelectedFileBytes, ruleFileDataAddress, ruleFileBytes, ruleSelectedFileDataAddress, ruleSelectedFileBytes;
    u8 notRuleResourceSlot, notRuleSelectedResourceSlot, ruleResourceSlot, ruleSelectedResourceSlot;
    u8 pad54[0xfc - 0x54];
    s16 hoverTextId;
    u8 pad_fe[2];
    s32 areaGroupIndex;
    u8 pad104[0x108 - 0x104];
    s32 miniWorldDataAddress;
    u16 previousSceneId;
    u16 previousSceneSubmode;
    s32 areaInfoWindowId;
    s32 firstGroupRecordAddress;
    u8 effectSlotStorage[0x248 - 0x118];
    s32 f248, hoverAreaId, cachedHoverAreaId, cachedInfoAreaId, lastInputAreaId, hoverSoundPrimed, f260;
    u8 pad264[0x448 - 0x264];
    WorldMapMiniGraphicsResources graphics;
    u8 pad57c[0x5c0 - 0x57c];
    u8 *characterRegionBackup, *characterPrefixBackup, *nextCharacterPrefixBackup;
} WorldMapMiniInitStateView;

typedef struct WorldMapMiniTilemapSizeAccess { u8 pad[0xc]; u16 a; u16 b; } WorldMapMiniTilemapSizeAccess;
extern s32 gUiWindowSharedHelpLayoutResource;

extern s32 FileEntry_AreAllDone(void);
extern void FileEntry_SetReadChunkSize(s32);
extern u16 *Scene_GetPreviousState(void);
extern void Graphics_ConfigureDisplayLayout(s32);
extern void Bg_ConfigureSubLayout(s32);
extern void GraphicsHeap_Init(s32);
extern void Scene_InitializeUiResources(s32);
extern void Efx_InitializeSceneRuntime(void);
extern void Scene_UpdateUiTask(void);
extern void Scene_DrawUiTask(void);
extern void GraphicsTransferQueue_FreeDeferredSourcesTask(void);
extern void Scene3D_SetupProjection(void);
extern void Efx_UpdateFrameTask(void);
extern void Graphics_SubmitFrameCommandsTask(void);
extern s32 MenuGraphics_FinishSpriteLoad(MenuGraphicsSpriteResource *);
extern void MenuGraphics_QueueSubObjTextures(MenuGraphicsSpriteResource *);
extern void MenuGraphics_QueueSubObjPalette(MenuGraphicsPaletteResource *);
extern s32 MenuGraphics_PollSpriteTextureTransfer(MenuGraphicsSpriteResource *);
extern void Auction_RequestSharedDataTables(void);
extern s32 UiTexture_GetOrLoad(s32, void *, s32, s32);
extern s32 UiLayout_Load(void *, s32);
extern s32 UiResource_AreLoadsComplete(void);
extern WorldMapMiniFileEntryView *FileEntry_OpenAndRead(void *, s32);
extern s32 FileEntry_GetSize(WorldMapMiniFileEntryView *);
extern s32 SystemData_PollLoads(void);
extern void FileEntry_Close(WorldMapMiniFileEntryView *);
extern s32 UiTexture_AddPaletteFromMemory(s32, s32, s32);
extern s32 UiTexture_PollTransfers(s32, s32);
extern s32 UiObj_Create(s32, s32, void *, s32);
extern void WorldMapMini_HandleBaseWindowMessage(void);
extern void WorldMapMini_HandleAreaInfoWindowMessage(void);
extern void UiTextPanel_AcquireGroup(void);
extern void UiTextPanel_SetGroupOffset(s32, s32, s32);
extern void UiTextPanel_Show(s32, s32, s32, s32);
extern u8 *WorldMapMini_AllocateEffectSlot(void);
extern s32 EfxCommon_CreateInstanceHandleThunk(s32, void *, void *);
extern void EfxCommon_StartCachedInstanceSequenceFromByteId(s32, s32);
extern void Auction_RunScreenFade(WorldMapMiniTaskContext *, s32);

void WorldMapMini_Initialize(WorldMapMiniTaskContext *task)
{
    s32 one;
    s32 miniWorldGraTextureId;
    s32 selectedAreaId;
    WorldMapMiniFileEntryView *miniWorldFileEntry, *notRuleFileEntry, *notRuleSelectedFileEntry, *ruleFileEntry, *ruleSelectedFileEntry;
    SaveAuctionState *worldData;
    s32 x, cursorCenterY;
    u8 *areaRectStateBase;
    u8 *cursorEffect;

w0:
    if (FileEntry_AreAllDone() == 0) { task->yieldCallback(1); goto w0; }
    FileEntry_SetReadChunkSize(0x40000);
    gWorldMapMiniRuntimeState = Mem_AllocFromHeap(6, 0x5d8, 3, 1);
    MI_CpuFill8(gWorldMapMiniRuntimeState, 0, 0x5d8);
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->f248 = -1;
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->hoverTextId = -1;
    {
        u16 *stateWords = Scene_GetPreviousState();
        u16 previousSceneId = stateWords[0];
        u16 previousSceneSubmode = stateWords[1];
        u32 returnSubmodeCandidate;
        stateWords = (u16 *)((u8 *)gWorldMapMiniRuntimeState + 0x100);
        stateWords[6] = previousSceneId;
        stateWords[7] = previousSceneSubmode;
        returnSubmodeCandidate = ((u16 *)((u8 *)gWorldMapMiniRuntimeState + 0x100))[7];
        gWorldMapMiniReturnSceneSubmode.returnSceneSubmode = returnSubmodeCandidate;
        if (returnSubmodeCandidate != 2 && returnSubmodeCandidate != 6) gWorldMapMiniReturnSceneSubmode.returnSceneSubmode = 6;
    }
    Graphics_ConfigureDisplayLayout(8);
    if (gWorldMapMiniReturnSceneSubmode.returnSceneSubmode == 2) Bg_ConfigureSubLayout(3);
    GraphicsHeap_Init(6);
    Scene_InitializeUiResources(6);
    Efx_InitializeSceneRuntime();
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->uiUpdateTask = Task_Create(6, (u32)Scene_UpdateUiTask, 0, 0xa9);
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->uiDrawTask = Task_Create(6, (u32)Scene_DrawUiTask, 0, 0xad);
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->deferredSourceFreeTask = Task_Create(6, (u32)GraphicsTransferQueue_FreeDeferredSourcesTask, 0, 0xb0);
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->projectionTask = Task_Create(6, (u32)Scene3D_SetupProjection, 0, 0xab);
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->efxUpdateTask = Task_Create(6, (u32)Efx_UpdateFrameTask, 0, 0xa8);
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->submitFrameCommandsTask = Task_Create(6, (u32)Graphics_SubmitFrameCommandsTask, 0, 0xac);
    switch (gWorldMapMiniReturnSceneSubmode.returnSceneSubmode) {
    case 2:
        WorldMapMini_BeginSubBgGraphicsLoad(6);
        {
            WorldMapMiniInitStateView *state = (WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState;
            MI_CpuFill8(&state->graphics.objSprites, 0, sizeof(state->graphics.objSprites));
            state->graphics.objSprites.textureOffset = -1;
            state->graphics.objSprites.heapId = 5;
            MenuGraphics_BeginResourceLoad(&MINI_GRAPHICS.objSprites, 0x52, 2);
        }
        {
            MenuGraphicsPaletteResource *palette = &MINI_GRAPHICS.objPalette;
            MI_CpuFill8(palette, 0, sizeof(*palette));
            palette->paletteOffset = -1;
            palette->heapId = 5;
            MenuGraphics_BeginResourceLoad(&MINI_GRAPHICS.objPalette, 0x51, 2);
        }
    w1:
        if (MenuGraphics_FinishSpriteLoad(&MINI_GRAPHICS.objSprites) == 0
            || MenuGraphics_FinishResourceLoad(&MINI_GRAPHICS.objPalette) == 0) {
            task->yieldCallback(1);
            goto w1;
        }
        MenuGraphics_QueueSubObjTextures(&MINI_GRAPHICS.objSprites);
        MenuGraphics_QueueSubObjPalette(&MINI_GRAPHICS.objPalette);
    w2:
        if (MenuGraphics_PollSpriteTextureTransfer(&MINI_GRAPHICS.objSprites) == 0
            || MenuGraphics_PollPaletteTransfer(&MINI_GRAPHICS.objPalette) == 0) {
            task->yieldCallback(1);
            goto w2;
        }
        WorldMapMini_WaitForSubBgGraphicsLoad(task);
        break;
    case 6:
        break;
    }
    Auction_RequestSharedDataTables();
    UiTexture_GetOrLoad(0, gWorldMapMiniReturnSceneSubmode.miniWorldBackTextureName, 1, 0);
    miniWorldGraTextureId = UiTexture_GetOrLoad(0, gWorldMapMiniReturnSceneSubmode.miniWorldGraTextureName, 1, 0);
    UiTexture_GetOrLoad(0, gWorldMapMiniReturnSceneSubmode.comFigureTextureName, 1, 0);
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->foundation4bitTextureId = UiTexture_GetOrLoad(0, gWorldMapMiniReturnSceneSubmode.aucFoundation4bitTextureName, 3, 0);
    UiTexture_GetOrLoad(0, gWorldMapMiniReturnSceneSubmode.aucFoundationTextureName, 3, 0);
    UiTexture_GetOrLoad(0, gWorldMapMiniReturnSceneSubmode.comSignalTextureName, 2, 0);
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->systemLayoutId = UiLayout_Load(gWorldMapMiniReturnSceneSubmode.aucSysLayoutName, 1);
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->mapLayoutId = UiLayout_Load(gWorldMapMiniReturnSceneSubmode.miniMapLayoutName, 1);
    gUiWindowSharedHelpLayoutResource = UiLayout_Load(gWorldMapMiniReturnSceneSubmode.helpLayoutName, 2);
w3:
    if (UiResource_AreLoadsComplete() == 0) { task->yieldCallback(1); goto w3; }
    miniWorldFileEntry = FileEntry_OpenAndRead(gWorldMapMiniReturnSceneSubmode.worldMiniPath, 6);
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->miniWorldDataAddress = miniWorldFileEntry->dataAddress;
    notRuleFileEntry = FileEntry_OpenAndRead(gWorldMapMiniReturnSceneSubmode.ssNotRulePalettePath, 6);
    notRuleSelectedFileEntry = FileEntry_OpenAndRead(gWorldMapMiniReturnSceneSubmode.ssNotRuleSelPalettePath, 6);
    ruleFileEntry = FileEntry_OpenAndRead(gWorldMapMiniReturnSceneSubmode.ssRulePalettePath, 6);
    ruleSelectedFileEntry = FileEntry_OpenAndRead(gWorldMapMiniReturnSceneSubmode.ssRuleSelPalettePath, 6);
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->notRuleFileDataAddress = notRuleFileEntry->dataAddress;
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->notRuleFileBytes = FileEntry_GetSize(notRuleFileEntry);
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->notRuleSelectedFileDataAddress = notRuleSelectedFileEntry->dataAddress;
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->notRuleSelectedFileBytes = FileEntry_GetSize(notRuleSelectedFileEntry);
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->ruleFileDataAddress = ruleFileEntry->dataAddress;
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->ruleFileBytes = FileEntry_GetSize(ruleFileEntry);
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->ruleSelectedFileDataAddress = ruleSelectedFileEntry->dataAddress;
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->ruleSelectedFileBytes = FileEntry_GetSize(ruleSelectedFileEntry);
w4:
    if (FileEntry_AreAllDone() == 0 || SystemData_PollLoads() == 0) { task->yieldCallback(1); goto w4; }
    FileEntry_Close(miniWorldFileEntry);
    FileEntry_Close(notRuleFileEntry);
    FileEntry_Close(notRuleSelectedFileEntry);
    FileEntry_Close(ruleFileEntry);
    FileEntry_Close(ruleSelectedFileEntry);
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->firstGroupRecordAddress = (s32)Auction_GetGroupRecord(0);
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->notRuleResourceSlot = UiTexture_AddPaletteFromMemory(miniWorldGraTextureId, ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->notRuleFileDataAddress, ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->notRuleFileBytes);
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->notRuleSelectedResourceSlot = UiTexture_AddPaletteFromMemory(miniWorldGraTextureId, ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->notRuleSelectedFileDataAddress, ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->notRuleSelectedFileBytes);
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->ruleResourceSlot = UiTexture_AddPaletteFromMemory(miniWorldGraTextureId, ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->ruleFileDataAddress, ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->ruleFileBytes);
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->ruleSelectedResourceSlot = UiTexture_AddPaletteFromMemory(miniWorldGraTextureId, ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->ruleSelectedFileDataAddress, ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->ruleSelectedFileBytes);
w5:
    if (UiTexture_PollTransfers(miniWorldGraTextureId, 0) == 0) { task->yieldCallback(1); goto w5; }
    Mem_Free((void *)((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->notRuleFileDataAddress);
    Mem_Free((void *)((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->notRuleSelectedFileDataAddress);
    Mem_Free((void *)((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->ruleFileDataAddress);
    Mem_Free((void *)((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->ruleSelectedFileDataAddress);
    selectedAreaId = SaveData_GetByteVariable(0x16);
    worldData = Auction_GetSavedState();
    if (gWorldMapMiniReturnSceneSubmode.returnSceneSubmode == 2) {
        ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->characterRegionBackup = Mem_AllocFromHeap(6, 0x1000, 3, 1);
        ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->characterPrefixBackup = Mem_AllocFromHeap(6, 0x400, 3, 1);
        ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->nextCharacterPrefixBackup = Mem_AllocFromHeap(6, 0x400, 3, 1);
        memcpy(((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->characterRegionBackup, ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->graphics.bgCharacters.characterData + 0x6000, 0x1000);
        memcpy(((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->characterPrefixBackup, ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->graphics.bgCharacters.characterData + 0x6000, 0x400);
        memcpy(((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->nextCharacterPrefixBackup, ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->graphics.bgCharacters.characterData + 0x7000, 0x400);
        ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->areaGroupIndex = Auction_GetAssignmentGroupIndex(selectedAreaId);
        gAuctionSelectedAreaId = worldData->groupLineupAreaIds[((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->areaGroupIndex][0];
    } else {
        if (selectedAreaId == 0x14) selectedAreaId = 2;
        gAuctionSelectedAreaId = selectedAreaId;
    }
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->hoverAreaId = 0;
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->cachedHoverAreaId = -1;
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->cachedInfoAreaId = -1;
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->lastInputAreaId = -1;
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->hoverSoundPrimed = 0;
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->baseWindowId = UiObj_Create(0, 0x7c, WorldMapMini_HandleBaseWindowMessage, 0);
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->areaMapWindowId = UiObj_Create(0, 0x7c, WorldMapMini_HandleAreaMapMessage, 0);
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->areaInfoWindowId = UiObj_Create(0, 0x7c, WorldMapMini_HandleAreaInfoWindowMessage, 0);
    if (gWorldMapMiniReturnSceneSubmode.returnSceneSubmode == 2) {
        WorldMapMini_LoadDetailItemIconTiles(task);
        WorldMapMini_RebuildDetailContent(((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->f260);
        WorldMapMini_QueueSubBgGraphicsAndWait(task);
        *(s32 *)((u8 *)gWorldMapMiniRuntimeState + 0x444) = (s32)WorldMapMini_CreateSpriteEntry(0, 0xb, 0x40, 0, 0);
    }
    Task_SetPostCallback((TaskRecord *)task, WorldMapMini_UpdateEffectTransformsAndSprites);
    task->yieldCallback(2);
    x = gAuctionSelectedAreaId;
    areaRectStateBase = (u8 *)gWorldMapMiniRuntimeState + x * 8;
    x = *(s16 *)(areaRectStateBase + 0x54) + *(s16 *)(areaRectStateBase + 0x58) / 2;
    cursorCenterY = *(s16 *)(areaRectStateBase + 0x56) + *(s16 *)(areaRectStateBase + 0x5a) / 2;
    UiTextPanel_AcquireGroup();
    UiTextPanel_SetGroupOffset(2, 0, 0x70);
    UiTextPanel_Show(0, 0x80, 0x23de, 0);
    WorldMapMini_UpdateAreaText(0);
    cursorEffect = WorldMapMini_AllocateEffectSlot();
    ((WorldMapMiniInitStateView *)gWorldMapMiniRuntimeState)->cursorEffect = cursorEffect;
    *(s32 *)(cursorEffect + 0x40) = x;
    *(s32 *)(cursorEffect + 0x44) = cursorCenterY;
    *(s32 *)(cursorEffect + 0x38) = 0;
    *(s32 *)(cursorEffect + 4) = EfxCommon_CreateInstanceHandleThunk(4, cursorEffect + 8, cursorEffect + 0x48);
    EfxCommon_StartCachedInstanceSequenceFromByteId(*(s32 *)(cursorEffect + 4), 1);
w6:
    if (FileEntry_AreAllDone() == 0) { task->yieldCallback(1); goto w6; }
    FileEntry_SetReadChunkSize(0x800);
    Auction_RunScreenFade(task, 0);
}

extern void MenuGraphics_ReleaseSubBgPalette(MenuGraphicsPaletteResource *, s32);
extern void MenuGraphics_ReleaseSubBgCharacters(MenuGraphicsCharacterResource *, u32, s32);
extern void MenuGraphics_ReleaseSubObjPalette(MenuGraphicsPaletteResource *, s32);

void WorldMapMini_ReleaseSubPalettesAndCharacters(s32 clearGraphicsMemory)
{
    MenuGraphics_ReleaseSubBgPalette(&MINI_GRAPHICS.bgPalette, clearGraphicsMemory);
    MenuGraphics_ReleaseSubBgCharacters(&MINI_GRAPHICS.bgCharacters, 0, clearGraphicsMemory);
    MenuGraphics_ReleaseSubObjPalette(&MINI_GRAPHICS.objPalette, clearGraphicsMemory);
}

extern void MenuGraphics_ReleaseSubBgTilemap(MenuGraphicsTilemapResource *, u32, s32);

void WorldMapMini_ReleaseSubBg0Tilemap(s32 clearVram)
{
    MenuGraphics_ReleaseSubBgTilemap(&MINI_GRAPHICS.bg0TilemapEntry53, 0, clearVram);
}

void WorldMapMini_ReleaseSubBgTilemaps(s32 clearVram)
{
    MenuGraphics_ReleaseSubBgTilemap(&MINI_GRAPHICS.bg0Tilemap, 0, clearVram);
    MenuGraphics_ReleaseSubBgTilemap(&MINI_GRAPHICS.bg2DetailTilemap, 2, clearVram);
    MenuGraphics_ReleaseSubBgTilemap(&MINI_GRAPHICS.bg2ValueTilemap, 2, clearVram);
    MenuGraphics_ReleaseSubBgTilemap(&MINI_GRAPHICS.bg0TilemapEntry53, 0, clearVram);
}

#pragma push
typedef struct WorldMapMiniCleanupStateView {
    TaskRecord *uiUpdateTask;
    TaskRecord *uiDrawTask;
    TaskRecord *deferredSourceFreeTask;
    TaskRecord *projectionTask;
    TaskRecord *efxUpdateTask;
    TaskRecord *submitFrameCommandsTask;
    s32 systemLayoutId, mapLayoutId;
    s32 baseWindowId, areaMapWindowId;
    u8 pad28[0xfc - 0x28];
    s16 hoverTextId;
    u8 pad_fe[0x108 - 0xfe];
    s32 miniWorldDataAddress;
    u8 pad10c[4];
    s32 areaInfoWindowId;
    u8 pad114[0x118 - 0x114];
    u8 effectSlots[4][0x4c];
    u8 pad_e[0x448 - 0x118 - 4 * 0x4c];
    WorldMapMiniGraphicsResources graphics;
    u8 pad57c[0x5c0 - 0x57c];
    s32 characterRegionBackup, characterPrefixBackup, nextCharacterPrefixBackup;
} WorldMapMiniCleanupStateView;

extern void UiTextPanel_HideById(s32);
extern void Efx_RequestHandleRelease(s32);
extern void UiObj_RequestDestroy(s32);
extern s32 UiObj_TestRegistryAbsence(s32);
extern void UiTextPanel_ReleaseGroup(void);
extern void SubOam_ClearRange(s32, s32);
extern void MenuGraphics_QueueSubOam(void);
extern void MenuGraphics_ReleaseSprites(MenuGraphicsSpriteResource *, s32);
extern void Efx_ReleaseSceneRuntimeResources(void);
extern void Scene_ReleaseUiResources(void);
extern void UiResource_FreeLoadedData(s32);
extern void UiTexture_ReleaseAll(void);
extern void UiResource_ReleaseAllLoadRequests(void);
extern void Scene_NoopUiCleanup(void);
extern void Auction_ReleaseSharedDataTables(void);
extern void GraphicsHeap_Shutdown(void);

#pragma opt_strength_reduction off
void WorldMapMini_Cleanup(WorldMapMiniTaskContext *task)
{
    s32 i;
    s32 windowId;
    Auction_RunScreenFade(task, 0x21);
    UiTextPanel_HideById(0x80);
    i = 0;
    goto cond;
body:
    if (*(s32 *)(((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->effectSlots[0] + i * 0x4c) != 0) {
        Efx_RequestHandleRelease(*(s32 *)(((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->effectSlots[0] + i * 0x4c + 4));
        *(s32 *)(((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->effectSlots[0] + i * 0x4c) = 0;
    }
    i++;
cond:
    if (i < 4) goto body;
    if (((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->hoverTextId != -1) TextObject_DestroyById(((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->hoverTextId);
    UiObj_RequestDestroy(((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->baseWindowId);
    UiObj_RequestDestroy(((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->areaMapWindowId);
    UiObj_RequestDestroy(((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->areaInfoWindowId);
    windowId = ((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->baseWindowId;
  w0:
    if (UiObj_TestRegistryAbsence(windowId) == 0) { task->yieldCallback(1); goto w0; }
    windowId = ((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->areaMapWindowId;
  w1:
    if (UiObj_TestRegistryAbsence(windowId) == 0) { task->yieldCallback(1); goto w1; }
    windowId = ((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->areaInfoWindowId;
  w2:
    if (UiObj_TestRegistryAbsence(windowId) == 0) { task->yieldCallback(1); goto w2; }
    task->yieldCallback(2);
    UiTextPanel_ReleaseGroup();
    windowId = 0;
  w3:
    if (UiObj_TestRegistryAbsence(windowId) == 0) { task->yieldCallback(1); goto w3; }
    Task_SetPostCallback((TaskRecord *)task, 0);
    Task_Kill(((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->uiUpdateTask);
    Task_Kill(((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->uiDrawTask);
    Task_Kill(((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->deferredSourceFreeTask);
    Task_Kill(((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->projectionTask);
    Task_Kill(((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->efxUpdateTask);
    Task_Kill(((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->submitFrameCommandsTask);
    switch (gWorldMapMiniReturnSceneSubmode.returnSceneSubmode) {
    case 2:
        SubOam_ClearRange(0, -1);
        MenuGraphics_QueueSubOam();
        MenuGraphics_ReleaseSprites(&((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->graphics.objSprites, 1);
        WorldMapMini_ReleaseSubPalettesAndCharacters(0);
        WorldMapMini_ReleaseSubBgTilemaps(0);
        WorldMapMini_ReleaseSubBg0Tilemap(0);
        break;
    case 6:
        break;
    }
    Efx_ReleaseSceneRuntimeResources();
    Scene_ReleaseUiResources();
    UiResource_FreeLoadedData(gUiWindowSharedHelpLayoutResource);
    gUiWindowSharedHelpLayoutResource = 0;
    UiResource_FreeLoadedData(((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->systemLayoutId);
    UiResource_FreeLoadedData(((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->mapLayoutId);
    UiTexture_ReleaseAll();
    UiResource_ReleaseAllLoadRequests();
    Scene_NoopUiCleanup();
    Auction_ReleaseSharedDataTables();
    if (((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->characterRegionBackup != 0) Mem_Free((void *)((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->characterRegionBackup);
    if (((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->characterPrefixBackup != 0) Mem_Free((void *)((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->characterPrefixBackup);
    if (((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->nextCharacterPrefixBackup != 0) Mem_Free((void *)((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->nextCharacterPrefixBackup);
    Mem_Free((void *)((WorldMapMiniCleanupStateView *)gWorldMapMiniRuntimeState)->miniWorldDataAddress);
    Mem_Free(gWorldMapMiniRuntimeState);
    gWorldMapMiniRuntimeState = 0;
    GraphicsHeap_Shutdown();
}
#pragma opt_strength_reduction reset
#pragma pop

#undef MINI_GRAPHICS

typedef struct WorldMapMiniAreaLookupView {
    s16 width;
    s16 height;
    s16 lookupSplitX;
    u8 pad6[2];
    u8 leftAreaIds[0x10];
    u8 rightAreaIds[0x10];
    u8 map[1];
} WorldMapMiniAreaLookupView;

typedef struct WorldMapMiniAreaHitTestStateAccess {
    u8 pad[0x108];
    WorldMapMiniAreaLookupView *areaLookup;
} WorldMapMiniAreaHitTestStateAccess;


u8 WorldMapMini_GetAreaAt(s32 x, s32 y)
{
    WorldMapMiniAreaLookupView *areaLookup = ((WorldMapMiniAreaHitTestStateAccess *)gWorldMapMiniRuntimeState)->areaLookup;
    u8 *areaIds;
    s32 packedAreaIndices;
    if (x < 0) return 0;
    if (y < 0) return 0;
    if (x >= areaLookup->width * 2) return 0;
    if (y >= areaLookup->height * 2) return 0;
    x /= 2;
    y /= 2;
    if (areaLookup->lookupSplitX > x) areaIds = areaLookup->leftAreaIds; else areaIds = areaLookup->rightAreaIds;
    packedAreaIndices = areaLookup->map[(y * areaLookup->width) / 2 + x / 2];
    if (x & 1) packedAreaIndices = (u8)(packedAreaIndices >> 4);
    return areaIds[packedAreaIndices & 0xf];
}

#pragma push
typedef struct WorldMapMiniFrameEffectAccess {
    s32 used;
    s32 efxHandle;
    u8 transform[0x30];
    s32 f38;
    s32 playbackEnabled;
    s32 f40;
    s32 f44;
    u8 pad48[4];
} WorldMapMiniFrameEffectAccess;

typedef struct WorldMapMiniFrameUpdateStateAccess {
    u8 pad[0x118];
    WorldMapMiniFrameEffectAccess frameEffects[4];
} WorldMapMiniFrameUpdateStateAccess;

extern void EfxCommon_SetHandlePlaybackAndDrawingEnabled(s32, s32);
extern void MTX_Identity43_(void *);
extern void MTX_TransApply43(void *, void *, s32, s32, s32);
extern void MTX_ScaleApply43(void *, void *, s32, s32, s32);
extern void WorldMapMini_DrawSprites(void);

#pragma opt_strength_reduction off
void WorldMapMini_UpdateEffectTransformsAndSprites(TaskRecord *task)
{
    s32 i;
    if (gWorldMapMiniRuntimeState == 0) return;
    i = 0;
    goto cond;
body:
    {
        WorldMapMiniFrameEffectAccess *worldMapMiniFrameEffect = &((WorldMapMiniFrameUpdateStateAccess *)gWorldMapMiniRuntimeState)->frameEffects[i];
        if (worldMapMiniFrameEffect->used != 0) {
            EfxCommon_SetHandlePlaybackAndDrawingEnabled(worldMapMiniFrameEffect->efxHandle, worldMapMiniFrameEffect->playbackEnabled);
            MTX_Identity43_(worldMapMiniFrameEffect->transform);
            MTX_TransApply43(worldMapMiniFrameEffect->transform, worldMapMiniFrameEffect->transform, (worldMapMiniFrameEffect->f40 << 12) / 100, ((-worldMapMiniFrameEffect->f44) << 12) / 100, -worldMapMiniFrameEffect->f38);
            MTX_ScaleApply43(worldMapMiniFrameEffect->transform, worldMapMiniFrameEffect->transform, 0x1000, 0x1000, 0x1000);
        }
    }
    i++;
cond:
    if (i < 4) goto body;
    WorldMapMini_DrawSprites();
}
#pragma opt_strength_reduction reset
#pragma pop

#pragma push
#pragma opt_propagation off

typedef struct WorldMapMiniCursorEffectAccess {
    u8 pad0[0x40];
    s32 x;
    s32 y;
} WorldMapMiniCursorEffectAccess;

typedef struct WorldMapMiniCursorPositionAccess {
    u8 pad[4];
    volatile u16 f4;
} WorldMapMiniCursorPositionAccess;

typedef struct WorldMapMiniCursorStateAccess {
    u8 pad0[0x2c];
    WorldMapMiniCursorEffectAccess *cursorEffect;
    u8 pad30[0x100 - 0x30];
    s32 assignmentGroupIndex;
    volatile s32 f104;
    u8 pad108[0x24c - 0x108];
    volatile s32 hoverAreaId;
    u8 pad250[8];
    volatile s32 lastInputAreaId;
    u8 pad25c[0x444 - 0x25c];
    WorldMapMiniCursorPositionAccess *f444;
} WorldMapMiniCursorStateAccess;


extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_HasOtherHitAt(s32, u8, u8);

void WorldMapMini_HandleCursorInput(void)
{
    WorldMapMiniCursorEffectAccess *cursorEffect = ((WorldMapMiniCursorStateAccess *)gWorldMapMiniRuntimeState)->cursorEffect;
    SaveAuctionState *savedState = Auction_GetSavedState();
    u16 heldKeys = Pad_GetHeld();
    s32 areaId;
    s32 i;
    WorldMapMiniCursorStateAccess *cursorState;
    s32 j;
    WorldMapMiniCursorPositionAccess *q;
    u8 touchCoordinatesYX[2];
    if (Touch_GetFlags() & 1) {
        if (Touch_GetPos(&touchCoordinatesYX[1], &touchCoordinatesYX[0]) != 0) {
            if (HitRects_HasOtherHitAt(0, touchCoordinatesYX[1], touchCoordinatesYX[0]) == 0) {
                s32 x = cursorEffect->x;
                s32 y = cursorEffect->y;
                s32 touchX = touchCoordinatesYX[1];
                s32 touchY = touchCoordinatesYX[0];
                s32 boxLeft = (s32)((u32)x - 8);
                s32 boxTop = (s32)((u32)y - 8);
                s32 boxRight = (s32)((u32)boxLeft + 16);
                s32 boxBottom = (s32)((u32)boxTop + 16);
                s32 inside;
                if (touchX < boxLeft || touchX > boxRight) {
                    inside = 0;
                } else if (touchY < boxTop || touchY > boxBottom) {
                    inside = 0;
                } else {
                    inside = 1;
                }
                if (inside == 0) {
                    if (touchX > x) heldKeys |= 0x10;
                    else if (touchX < x) heldKeys |= 0x20;
                    if (touchY > y) heldKeys |= 0x80;
                    else if (touchY < y) heldKeys |= 0x40;
                }
            }
        }
    }
    if (heldKeys & 0x40) cursorEffect->y = (s32)((u32)cursorEffect->y - 3);
    if (heldKeys & 0x80) cursorEffect->y = (s32)((u32)cursorEffect->y + 3);
    if (heldKeys & 0x10) cursorEffect->x = (s32)((u32)cursorEffect->x + 3);
    if (heldKeys & 0x20) cursorEffect->x = (s32)((u32)cursorEffect->x - 3);
    if (cursorEffect->x > 0xf8) cursorEffect->x = 0xf8;
    if (cursorEffect->x < 8) cursorEffect->x = 8;
    if (cursorEffect->y < 0x14) cursorEffect->y = 0x14;
    if (cursorEffect->y > 0x78) cursorEffect->y = 0x78;
    ((WorldMapMiniCursorStateAccess *)gWorldMapMiniRuntimeState)->hoverAreaId = 0;
    areaId = WorldMapMini_GetAreaAt(cursorEffect->x, cursorEffect->y);
    if (areaId <= 0) return;
    if (WorldMap_IsAreaEntryEnabled(areaId) == 0) return;
    cursorState = (WorldMapMiniCursorStateAccess *)gWorldMapMiniRuntimeState;
    q = cursorState->f444;
    if (q != 0) {
        j = 0;
        i = j;
        goto cond;
    body:
        {
            s32 lineupAreaId = *((s8 *)savedState->groupLineupAreaIds + cursorState->assignmentGroupIndex * 5 + i);
            if (lineupAreaId != 0 && areaId == lineupAreaId) goto done;
        }
        j++;
        i++;
    cond:
        if (i < 5) goto body;
    done:
        if (i == 5) return;
        q->f4 = j * 32 + 0x40;
        (*(volatile s8 *)&gAuctionSelectedAreaId) = areaId;
        {
            s32 selectedAreaId = (*(volatile s8 *)&gAuctionSelectedAreaId);
            ((WorldMapMiniCursorStateAccess *)gWorldMapMiniRuntimeState)->hoverAreaId = selectedAreaId;
            if (((WorldMapMiniCursorStateAccess *)gWorldMapMiniRuntimeState)->lastInputAreaId == selectedAreaId) return;
            ((WorldMapMiniCursorStateAccess *)gWorldMapMiniRuntimeState)->lastInputAreaId = selectedAreaId;
            ((WorldMapMiniCursorStateAccess *)gWorldMapMiniRuntimeState)->f104 = 0;
        }
    } else {
        s32 selectedAreaId;
        (*(volatile s8 *)&gAuctionSelectedAreaId) = areaId;
        selectedAreaId = (*(volatile s8 *)&gAuctionSelectedAreaId);
        cursorState->hoverAreaId = selectedAreaId;
        if (((WorldMapMiniCursorStateAccess *)gWorldMapMiniRuntimeState)->lastInputAreaId == selectedAreaId) return;
        ((WorldMapMiniCursorStateAccess *)gWorldMapMiniRuntimeState)->lastInputAreaId = selectedAreaId;
        ((WorldMapMiniCursorStateAccess *)gWorldMapMiniRuntimeState)->f104 = 0;
    }
}
#pragma pop

extern s32 UiTextPanel_GetTouchStateById(s32);

u16 WorldMapMini_Run(WorldMapMiniTaskContext *task)
{
    u32 pressedButtons;
    WorldMapMini_Initialize(task);
    for (;;) {
        pressedButtons = Pad_GetPressed();
        if (Touch_GetFlags() & 2) {
            if (UiTextPanel_GetTouchStateById(0x80) == 3) pressedButtons = 2;
        }
        if (pressedButtons & 2) {
            Sound_PlayMenuEffect(4);
            break;
        }
        WorldMapMini_HandleCursorInput();
        WorldMapMini_UpdateAreaText(1);
        task->yieldCallback(1);
    }
    WorldMapMini_Cleanup(task);
    return gWorldMapMiniReturnSceneSubmode.returnSceneSubmode;
}
