#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_strength_reduction off

typedef struct WorldMapMiniAreaElementView {
    u8 pad0[8];
    u32 lo : 22;
    u32 visible : 1;
} WorldMapMiniAreaElementView;
typedef struct WorldMapMiniLayoutGeometryView {
    u8 pad0[4]; s16 layoutX, layoutY; u16 layoutWidth, layoutHeight;
    s16 elementX, elementY; u16 elementWidth, elementHeight;
} WorldMapMiniLayoutGeometryView;
typedef struct WorldMapMiniAreaGroupRecordView {
    u8 b0;
    u8 pad1[7];
    u8 firstAreaId, secondAreaId, thirdAreaId, fourthAreaId, fifthAreaId;
} WorldMapMiniAreaGroupRecordView;
typedef struct WorldMapMiniAreaGroupSourceView {
    u8 pad0[0x74];
    s8 areaGroupSlotPrefix[1];
} WorldMapMiniAreaGroupSourceView;
typedef struct Ent {
    u8 pad[0x54];
} Ent;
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

extern WorldMapMiniAreaMapStateView *gWorldMapMiniRuntimeState;
extern u16 gWorldMapMiniReturnSceneSubmode;
extern s8 gAuctionSelectedAreaId;
extern WorldMapMiniAreaGroupSourceView *Auction_GetSavedState(void);
extern WorldMapMiniLayoutGeometryView *UiElements_BuildFromLayout(void *, u32, s32, WorldMapMiniAreaMapObjectView *);
extern void UiObj_SetRect(WorldMapMiniAreaMapObjectView *, s32, s32, u32, u32);
extern void UiObj_SetDrawPriority(WorldMapMiniAreaMapObjectView *, s32);
extern void *UiElement_FindById(void *, s32);
extern s32 UiElement_GetAssociatedMatchCount(void *);
extern WorldMapMiniLayoutGeometryView *UiElement_GetFollowingElement(void *, s32);
extern void UiElement_SetVisibleWithChildren(void *, s32);
extern void UiObj_ShowTree(WorldMapMiniAreaMapObjectView *);
extern s32 WorldMap_IsAreaEntryEnabled(s32);
extern void UiImage_ResetPaletteBank(void *);
extern s32 Auction_GetAssignedBidder(s32);
extern void UiImage_SetPaletteBank(void *, u32);
extern WorldMapMiniAreaGroupRecordView *Auction_GetAssignmentGroupData(s32);
extern void WorldMapMini_UpdateAreaIndicatorVisuals(s32, WorldMapMiniAreaMapObjectView *);
extern void WorldMapMini_UpdateAreaElementVisuals(s32, WorldMapMiniAreaMapObjectView *, s32);
extern s32 Stub_ReturnZero(WorldMapMiniAreaMapObjectView *, s32);

s32 WorldMapMini_HandleAreaMapMessage(WorldMapMiniAreaMapObjectView *self, u32 *message)
{
    WorldMapMiniAreaGroupSourceView *worldData;
    worldData = Auction_GetSavedState();
    switch (message[0]) {
    case 1: {
        WorldMapMiniLayoutGeometryView *geometry;
        void *areaElementList;
        s32 areaElementIndex;
        u32 mapLayoutId = gWorldMapMiniRuntimeState->mapLayoutId;
        if (self == 0) {
            geometry = 0;
        } else {
            geometry = UiElements_BuildFromLayout((u8 *)self + 0x24, mapLayoutId, 1, self);
        }
        UiObj_SetRect(self, geometry->layoutX, geometry->layoutY, geometry->layoutWidth, geometry->layoutHeight);
        UiObj_SetDrawPriority(self, 0x64);
        areaElementList = UiElement_FindById((u8 *)self + 0x24, 0);
        areaElementIndex = 0;
        goto c1;
    b1:
        geometry = UiElement_GetFollowingElement(areaElementList, areaElementIndex);
        areaElementIndex++;
        *(s16 *)((u8 *)gWorldMapMiniRuntimeState + areaElementIndex * 8 + 0x54) = geometry->elementX;
        *(s16 *)((u8 *)gWorldMapMiniRuntimeState + areaElementIndex * 8 + 0x56) = geometry->elementY;
        *(u16 *)((u8 *)gWorldMapMiniRuntimeState + areaElementIndex * 8 + 0x58) = geometry->elementWidth;
        *(u16 *)((u8 *)gWorldMapMiniRuntimeState + areaElementIndex * 8 + 0x5a) = geometry->elementHeight;
    c1:
        if (areaElementIndex < UiElement_GetAssociatedMatchCount(areaElementList)) goto b1;
        UiElement_SetVisibleWithChildren(UiElement_FindById((u8 *)self + 0x24, 0x14), 0);
        UiObj_ShowTree(self);
        break;
    }
    case 8: {
        s32 areaVisible;
        s32 areaId;
        WorldMapMiniAreaElementView *areaElement;
        void *areaElementList;
        s32 i;

        areaElementList = UiElement_FindById((u8 *)self + 0x24, 0);
        i = 0;
        goto c2;
    b2:
        areaVisible = WorldMap_IsAreaEntryEnabled(i + 1) != 0 ? 1 : 0;
        {
            WorldMapMiniAreaElementView *areaElement = (WorldMapMiniAreaElementView *)UiElement_GetFollowingElement(areaElementList, i);
            UiImage_ResetPaletteBank(areaElement);
            areaElement->visible = areaVisible;
        }
        i++;
    c2:
        if (i < UiElement_GetAssociatedMatchCount(areaElementList)) goto b2;
        if (gWorldMapMiniReturnSceneSubmode == 2) {
            i = 0;
            goto c3;
        b3:
            {
                areaId = *(s8 *)((u8 *)worldData + gWorldMapMiniRuntimeState->areaGroupIndex * 5 + 0x74 + i);
                if (areaId != 0) {
                    u32 paletteBankIndex;
                    areaElement = (WorldMapMiniAreaElementView *)UiElement_GetFollowingElement(areaElementList, areaId - 1);
                    if (Auction_GetAssignedBidder(areaId) == 0x20) {
                        if (gAuctionSelectedAreaId == areaId) paletteBankIndex = gWorldMapMiniRuntimeState->ruleSelectedResourceSlot; else paletteBankIndex = gWorldMapMiniRuntimeState->ruleResourceSlot;
                    } else {
                        if (gAuctionSelectedAreaId == areaId) paletteBankIndex = gWorldMapMiniRuntimeState->notRuleSelectedResourceSlot; else paletteBankIndex = gWorldMapMiniRuntimeState->notRuleResourceSlot;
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
                WorldMapMiniAreaGroupRecordView *areaGroup = Auction_GetAssignmentGroupData(i);
                if (areaGroup->b0 != 0) {
                    WorldMapMini_UpdateAreaIndicatorVisuals(areaGroup->firstAreaId, self);
                    WorldMapMini_UpdateAreaIndicatorVisuals(areaGroup->secondAreaId, self);
                    WorldMapMini_UpdateAreaIndicatorVisuals(areaGroup->thirdAreaId, self);
                    WorldMapMini_UpdateAreaIndicatorVisuals(areaGroup->fourthAreaId, self);
                    WorldMapMini_UpdateAreaIndicatorVisuals(areaGroup->fifthAreaId, self);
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
                WorldMapMiniAreaGroupRecordView *areaGroup = Auction_GetAssignmentGroupData(i);
                if (areaGroup->b0 != 0) {
                    WorldMapMini_UpdateAreaElementVisuals(areaGroup->firstAreaId, self, groupColorIndex);
                    WorldMapMini_UpdateAreaElementVisuals(areaGroup->secondAreaId, self, groupColorIndex);
                    WorldMapMini_UpdateAreaElementVisuals(areaGroup->thirdAreaId, self, groupColorIndex);
                    WorldMapMini_UpdateAreaElementVisuals(areaGroup->fourthAreaId, self, groupColorIndex);
                    WorldMapMini_UpdateAreaElementVisuals(areaGroup->fifthAreaId, self, groupColorIndex);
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
