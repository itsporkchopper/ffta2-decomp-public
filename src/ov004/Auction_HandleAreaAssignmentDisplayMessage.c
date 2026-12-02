#include "auction_state.h"
#include "ui_object.h"
#pragma opt_lifetimes off
#pragma opt_propagation off

extern AuctionControl gAuction;
extern s8 gAuctionSelectedAreaId;
extern u8 *UiElements_BuildFromLayout(void *, u32, int, u8 *);
extern void UiObj_SetRect(u8 *, int, int, int, int);
extern void UiObj_SetDrawPriority(u8 *, int);
extern void UiObj_ShowTree(u8 *);
extern int Stub_ReturnZero(u8 *, int);
extern u8 *UiElement_FindById(void *, int);
extern void UiElement_SetVisibleWithChildren(u8 *, int);
extern int WorldMap_IsAreaEntryEnabled(int);
extern UiElement *UiElement_GetFollowingElement(u8 *, int);
extern int UiElement_GetAssociatedMatchCount(u8 *);
extern void UiImage_ResetPaletteBank(UiElement *);
extern void UiImage_SetPaletteBank(UiElement *, int);
extern int Auction_GetAssignedBidder(int);


#pragma opt_strength_reduction off
int Auction_HandleAreaAssignmentDisplayMessage(u8 *window, int *message)
{
    int messageKind = *message;
    switch (messageKind) {
    case 1: {
        u8 *layoutRecord;
        u32 resourceArg = gAuction.runtime->miniMapLayoutResource;
        if (window == 0) {
            layoutRecord = 0;
        } else {
            layoutRecord = UiElements_BuildFromLayout(&((UiObj *)window)->elementStorage, resourceArg, 1, window);
        }
        UiObj_SetRect(window, *(s16 *)(layoutRecord + 4), *(s16 *)(layoutRecord + 6), *(u16 *)(layoutRecord + 8), *(u16 *)(layoutRecord + 10));
        UiElement_SetVisibleWithChildren(UiElement_FindById(&((UiObj *)window)->elementStorage, 0x14), 0);
        UiObj_SetDrawPriority(window, 0x64);
        UiObj_ShowTree(window);
        break;
    }
    case 8: {
        u8 *areaListElement = UiElement_FindById(&((UiObj *)window)->elementStorage, 0);
        int i, areaEnabled;
        i = 0;
        goto c1;
b1:
        areaEnabled = WorldMap_IsAreaEntryEnabled(i + 1) != 0 ? 1 : 0;
        {
            UiElement *areaElement = UiElement_GetFollowingElement(areaListElement, i);
            UiImage_ResetPaletteBank(areaElement);
            areaElement->visible = areaEnabled;
        }
        i++;
c1:
        if (i < UiElement_GetAssociatedMatchCount(areaListElement)) goto b1;
        i = 0;
        goto c2;
b2:
        {
            s8 *areaIds = gAuction.runtime->assignmentAreaIds;
            int areaId = areaIds[i];
            if (areaId != 0) {
                UiElement *areaElement = UiElement_GetFollowingElement(areaListElement, areaId - 1);
                int paletteBank;
                if (Auction_GetAssignedBidder(areaId) == 0x20) {
                    if (gAuctionSelectedAreaId == areaId) paletteBank = gAuction.runtime->areaPaletteBanks[3];
                    else paletteBank = gAuction.runtime->areaPaletteBanks[2];
                } else {
                    if (gAuctionSelectedAreaId == areaId) paletteBank = gAuction.runtime->areaPaletteBanks[1];
                    else paletteBank = gAuction.runtime->areaPaletteBanks[0];
                }
                UiImage_SetPaletteBank(areaElement, paletteBank);
            }
        }
        i++;
c2:
        if (i < 5) goto b2;
        break;
    }
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
