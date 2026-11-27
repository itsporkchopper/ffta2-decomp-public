#include "types.h"

typedef struct AuctionSubProgressChoiceFlagsView { u8 pad[0x9f]; u8 x : 3; u8 f3 : 1; u8 f4 : 1; u8 f5 : 1; u8 f6 : 1; u8 f7 : 1; u8 g0 : 1; } AuctionSubProgressChoiceFlagsView;
extern AuctionSubProgressChoiceFlagsView *Auction_GetSavedState(void);

u32 AuctionSub_HasAnyProgressChoiceFlag(void)
{
    AuctionSubProgressChoiceFlagsView *choiceFlags = Auction_GetSavedState();
    return choiceFlags->f4 | choiceFlags->f3 | choiceFlags->f5 | choiceFlags->f6 | choiceFlags->f7 | choiceFlags->g0;
}
