#include "types.h"

typedef struct {
    u8 values[4];
    u8 snapshotValues[4];
} AuctionBidderSlotValueRow;

typedef struct {
    s32 bidderCount;
    AuctionBidderSlotValueRow bidderRows[6];
} AuctionBidderSlotValuesStorage;

// linker-alias: gAuctionFirstBidderSlotValue0 gAuctionBidderListCount 0x4 .bss
// linker-alias: gAuctionFirstBidderSlotValue1 gAuctionBidderListCount 0x5 .bss
// linker-alias: gAuctionFirstBidderSlotValue2 gAuctionBidderListCount 0x6 .bss
// linker-alias: gAuctionFirstBidderSlotValue3 gAuctionBidderListCount 0x7 .bss
// linker-alias: gAuctionFirstBidderSlotValue0Snapshot gAuctionBidderListCount 0x8 .bss
// linker-alias: gAuctionFirstBidderSlotValue1Snapshot gAuctionBidderListCount 0x9 .bss
// linker-alias: gAuctionFirstBidderSlotValue2Snapshot gAuctionBidderListCount 0xa .bss
// linker-alias: gAuctionFirstBidderSlotValue3Snapshot gAuctionBidderListCount 0xb .bss
// linker-alias: gAuctionBidderSlotValueRowsAfterFirst gAuctionBidderListCount 0xc .bss
AuctionBidderSlotValuesStorage gAuctionBidderListCount;
