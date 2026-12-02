#include "auction_state.h"
#include "ui_object.h"

extern AuctionControl gAuction;
extern u8 *UiElements_BuildFromLayout(void *, u32, int, u8 *);
extern void UiObj_SetRect(u8 *, int, int, int, int);
extern void UiObj_SetDrawPriority(u8 *, int);
extern void UiObj_ShowTree(u8 *);
extern int Stub_ReturnZero(u8 *, int);
extern UiElement *UiElement_FindById(void *, int);
extern void Auction_UpdateSelectedRecordText(u8 *);

int Auction_HandleRecordChoiceLayout4Message(u8 *window, int *message)
{
    switch (*message) {
    case 1: {
        u8 *layoutHeader;
        u32 layoutResource = gAuction.runtime->miniMapLayoutResource;
        if (window == 0) {
            layoutHeader = 0;
        } else {
            layoutHeader = UiElements_BuildFromLayout(&((UiObj *)window)->elementStorage, layoutResource, 4, window);
        }
        UiObj_SetRect(window, *(s16 *)(layoutHeader + 4), *(s16 *)(layoutHeader + 6), *(u16 *)(layoutHeader + 8), *(u16 *)(layoutHeader + 10));
        UiObj_SetDrawPriority(window, 0x64);
        gAuction.runtime->recordTextRefreshPending = 0;
        Auction_UpdateSelectedRecordText(window);
        UiElement_FindById(&((UiObj *)window)->elementStorage, 3)->visible = 0;
        UiElement_FindById(&((UiObj *)window)->elementStorage, 2)->visible = 1;
        UiObj_ShowTree(window);
        break;
    }
    case 8:
        {
            AuctionRuntime *auctionRuntime = gAuction.runtime;
            if (auctionRuntime->recordTextRefreshPending != 0) {
                auctionRuntime->recordTextRefreshPending = 0;
                Auction_UpdateSelectedRecordText(window);
            }
        }
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
