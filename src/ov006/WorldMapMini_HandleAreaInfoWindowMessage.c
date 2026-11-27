#include "types.h"
#pragma opt_lifetimes off

typedef struct WorldMapMiniInfoLayoutGeometryView {
    u8 pad0[4];
    s16 layoutX;
    s16 layoutY;
    u16 layoutWidth;
    u16 layoutHeight;
} WorldMapMiniInfoLayoutGeometryView;

typedef struct WorldMapMiniInfoElementFlagsView {
    u8 pad0[8];
    u32 flags;
} WorldMapMiniInfoElementFlagsView;

typedef struct WorldMapMiniInfoStateView {
    u8 pad[0x1c];
    u32 mapLayoutId;
    u8 pad20[0x5d0 - 0x20];
    u32 infoTextRefreshPending;
    u32 infoMessageId;
} WorldMapMiniInfoStateView;

extern WorldMapMiniInfoStateView *gWorldMapMiniRuntimeState;
extern s8 gAuctionSelectedAreaId;
extern WorldMapMiniInfoLayoutGeometryView *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void UiObj_SetRect(void *, s32, s32, u32, u32);
extern void UiObj_ShowTree(void *);
extern s32 Stub_ReturnZero(void *, u32);
extern void UiObj_SetDrawPriority(void *, u32);
extern WorldMapMiniInfoElementFlagsView *UiElement_FindById(void *, u32);
extern s32 Auction_GetAssignmentGroupIndex(s32);
extern s32 Auction_GetAssignmentGroupFlagMaskOne(s32);
extern s32 Auction_GetAssignedBidder(s32);
extern void UiText_SetMessage(void *, u32, u32);
extern void UiText_SetString(void *, u32, u32);
extern void Msg_GetString(u32, u32 *, u32 *);
extern u32 Text_GetNextSegment(u32);

s32 WorldMapMini_HandleAreaInfoWindowMessage(u8 *window, u32 *messageWords)
{
    switch (*messageWords) {
    case 1: {
        WorldMapMiniInfoLayoutGeometryView *layoutRect;
        WorldMapMiniInfoElementFlagsView *visibilityElement;
        u32 mapLayoutId = gWorldMapMiniRuntimeState->mapLayoutId;
        if (window == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(window + 0x24, mapLayoutId, 4, window);
        }
        UiObj_SetRect(window, layoutRect->layoutX, layoutRect->layoutY, layoutRect->layoutWidth, layoutRect->layoutHeight);
        UiObj_SetDrawPriority(window, 0x64);
        visibilityElement = UiElement_FindById(window + 0x24, 3);
        visibilityElement->flags &= ~0x400000;
        visibilityElement = UiElement_FindById(window + 0x24, 2);
        visibilityElement->flags |= 0x400000;
        UiObj_ShowTree(window);
        break;
    }
    case 8: {
        u32 areaStatusMessageId;
        s32 assignmentGroupFlagMaskOne;
        s32 y;
        u32 textSegmentAddress[1];
        void *textElement;
        WorldMapMiniInfoStateView *infoState;
        assignmentGroupFlagMaskOne = Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(gAuctionSelectedAreaId));
        y = Auction_GetAssignedBidder(gAuctionSelectedAreaId);
        if (y == 0x20 || assignmentGroupFlagMaskOne != 0) {
            areaStatusMessageId = 0x32e8;
        } else {
            areaStatusMessageId = y + 0x32c8;
        }
        UiText_SetMessage(UiElement_FindById(window + 0x24, 1), (u16)areaStatusMessageId, 0);
        infoState = gWorldMapMiniRuntimeState;
        if (infoState->infoTextRefreshPending != 0) {
            infoState->infoTextRefreshPending = 0;
            Msg_GetString((u16)gWorldMapMiniRuntimeState->infoMessageId, textSegmentAddress, 0);
            UiText_SetString(UiElement_FindById(window + 0x24, 4), textSegmentAddress[0], 0);
            textElement = UiElement_FindById(window + 0x24, 5);
            if (textSegmentAddress[0] != 0) {
                textSegmentAddress[0] = Text_GetNextSegment(textSegmentAddress[0]);
            }
            UiText_SetString(textElement, textSegmentAddress[0], 0);
            textElement = UiElement_FindById(window + 0x24, 6);
            if (textSegmentAddress[0] != 0) {
                textSegmentAddress[0] = Text_GetNextSegment(textSegmentAddress[0]);
            }
            UiText_SetString(textElement, textSegmentAddress[0], 0);
        }
        break;
    }
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}

#pragma opt_lifetimes reset
