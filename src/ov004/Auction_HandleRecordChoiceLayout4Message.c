#include "types.h"

typedef struct { u32 a; u32 b; u8 *runtime; } AuctionRecordChoiceGlobalPrefixView;
extern AuctionRecordChoiceGlobalPrefixView gAuction;
typedef struct { u32 w[2]; u32 a : 22; u32 visible : 1; } AuctionRecordChoiceVisibilityElementPrefixView;
extern u8 *UiElements_BuildFromLayout(u8 *, u32, int, u8 *);
extern void UiObj_SetRect(u8 *, int, int, int, int);
extern void UiObj_SetDrawPriority(u8 *, int);
extern void UiObj_ShowTree(u8 *);
extern int Stub_ReturnZero(u8 *, int);
extern AuctionRecordChoiceVisibilityElementPrefixView *UiElement_FindById(u8 *, int);
extern void Auction_UpdateSelectedRecordText(u8 *);

int Auction_HandleRecordChoiceLayout4Message(u8 *window, int *message)
{
    switch (*message) {
    case 1: {
        u8 *layoutHeader;
        u32 layoutResource = *(u32 *)(gAuction.runtime + 0x28);
        if (window == 0) {
            layoutHeader = 0;
        } else {
            layoutHeader = UiElements_BuildFromLayout(window + 0x24, layoutResource, 4, window);
        }
        UiObj_SetRect(window, *(s16 *)(layoutHeader + 4), *(s16 *)(layoutHeader + 6), *(u16 *)(layoutHeader + 8), *(u16 *)(layoutHeader + 10));
        UiObj_SetDrawPriority(window, 0x64);
        gAuction.runtime[0x8d9c] = 0;
        Auction_UpdateSelectedRecordText(window);
        UiElement_FindById(window + 0x24, 3)->visible = 0;
        UiElement_FindById(window + 0x24, 2)->visible = 1;
        UiObj_ShowTree(window);
        break;
    }
    case 8:
        {
            u8 *auctionRuntime = gAuction.runtime;
            if (*(s8 *)(auctionRuntime + 0x8d00 + 0x9c) != 0) {
                *(u8 *)(auctionRuntime + 0x8000 + 0xd9c) = 0;
                Auction_UpdateSelectedRecordText(window);
            }
        }
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
