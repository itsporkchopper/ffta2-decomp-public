#include "auction_state.h"

typedef struct {
    AuctionMainGraphics *mainGraphics;
    AuctionAuxGraphics *auxGraphics;
    struct AuctionRuntime *runtime;
} AuctionControlPointers;

typedef char AuctionControlPointersSizeCheck[(sizeof(AuctionControlPointers) == 0xc) ? 1 : -1];

/* The matching readers use the original symbol for this three-pointer prefix. */
// linker-alias: gAuction gAuctionControlPointers 0 .bss
AuctionControlPointers gAuctionControlPointers;
