#include "types.h"

typedef struct { u32 a; u32 b; u8 *runtime; } AuctionRecordChoiceGlobalPrefixView;
extern AuctionRecordChoiceGlobalPrefixView gAuction;
extern u8 *UiElements_BuildFromLayout(u8 *, u32, int, u8 *);
extern void UiObj_SetRect(u8 *, int, int, int, int);
extern void UiObj_SetDrawPriority(u8 *, int);
extern void UiObj_ShowTree(u8 *);
extern int Stub_ReturnZero(u8 *, int);

int Auction_HandleRecordChoiceLayout0Message(u8 *window, int *message)
{
    if (*message == 1) {
        u8 *layoutHeader;
        u32 layoutResource = *(u32 *)(gAuction.runtime + 0x28);
        if (window == 0) {
            layoutHeader = 0;
        } else {
            layoutHeader = UiElements_BuildFromLayout(window + 0x24, layoutResource, 0, window);
        }
        UiObj_SetRect(window, *(s16 *)(layoutHeader + 4), *(s16 *)(layoutHeader + 6), *(u16 *)(layoutHeader + 8), *(u16 *)(layoutHeader + 10));
        UiObj_SetDrawPriority(window, 0x64);
        UiObj_ShowTree(window);
    } else {
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
