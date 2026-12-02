#include "ui_object.h"

#include "save_data.h"

extern UiElement *UiElement_FindById(void *, u32);
extern UiElement *UiElement_GetFollowingElement(void *, s32);
extern s32 Auction_GetAssignmentGroupIndex(s32);
extern s32 Auction_GetAssignmentGroupFlagMaskOne(s32);
extern s32 Auction_GetAssignedBidder(s32);
extern u32 UiImage_GetDescriptorTextureRectIndex(void *);
extern void UiImage_SetTextureRectIndex(void *, u32);
extern SaveAuctionState *Auction_GetSavedState(void);
extern s32 WorldMap_IsAreaEntryEnabled(s32);
extern s32 Auction_TestMappedAssignmentGroupFlag(s32);

void WorldMapMini_UpdateAreaIndicatorVisuals(s32 areaId, u8 *uiObject)
{
    UiElement *followingElement;
    s32 flagMaskOne;
    s32 assignedBidder;
    SaveAuctionState *savedState;
    if (areaId == 0) {
        return;
    }
    flagMaskOne = Auction_GetAssignmentGroupFlagMaskOne(Auction_GetAssignmentGroupIndex(areaId));
    assignedBidder = Auction_GetAssignedBidder(areaId);
    followingElement = UiElement_GetFollowingElement(UiElement_FindById(&((UiObj *)uiObject)->elementStorage, 0x14), areaId - 1);
    if (assignedBidder == 0x20 || flagMaskOne != 0) {
        followingElement->flagsWord |= UI_ELEMENT_FLAG_VISIBLE;
        UiImage_SetTextureRectIndex(followingElement, UiImage_GetDescriptorTextureRectIndex(followingElement));
    }
    savedState = Auction_GetSavedState();
    if (WorldMap_IsAreaEntryEnabled(areaId) == 0) {
        return;
    }
    if ((u32)(savedState->flagBytes[0] << 31) >> 31 == 0) {
        return;
    }
    if (Auction_TestMappedAssignmentGroupFlag(areaId) != 0) {
        return;
    }
    followingElement->flagsWord |= UI_ELEMENT_FLAG_VISIBLE;
    UiImage_SetTextureRectIndex(followingElement, 0x39);
}
