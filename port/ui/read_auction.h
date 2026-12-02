/* The auction's bidding overlay (ov004) for the one-screen Commerce view,
 * read from game memory (docs/native/views/remaining.md section 2). RAM
 * reads only: no game function is called. */
#ifndef PORT_UI_READ_AUCTION_H
#define PORT_UI_READ_AUCTION_H

enum { AUCTION_LANES = 6, AUCTION_CHIPS = 4, AUCTION_TICKS = 8 };

/* RT+0x68[i]: the chip a bidder has picked for the next tick */
enum { AUCTION_PICK_NONE = 4, AUCTION_PICK_SPENT = 5 };

typedef struct {
    int active;                    /* lane +0x10 */
    int clan;                      /* lane +0x13 (name 13000 + id; 0x20 is the player) */
    int points;                    /* lane +0x12: points bid so far */
    int tokens[AUCTION_CHIPS];     /* chips left per value (gAuctionFirstBidderSlotValue0 + 8i) */
    int pick;                      /* RT+0x68[i]: 0-3 a chip, 4 none, 5 spent */
} AuctionLane;

typedef struct {
    int area;                      /* gAuctionSelectedAreaId: the lot (name 4000 + area) */
    int lot_item;                  /* AS+0x2c + 2 * area: an item lot (11000 + item), 0 for the area */
    int holder;                    /* the area's champion clan (byte var 0xa9 + area) */
    int round, rounds;             /* RT+0x972 (0-based), RT+0x973 */
    int bidding;                   /* RT+0x96f: the clock runs */
    int timer, length;             /* RT+0x60 / RT+0x64 frames */
    int tick_count, tick;          /* RT+0xcc ticks, RT+0x96d the current one */
    int tick_frame[AUCTION_TICKS]; /* RT+0xd0: the frame each tick spends the picks */
    int retire_open;               /* RT+0x9a0: the retire prompt is up */
    int retired;                   /* RT+0x9f0: the round was retired or skipped */
    int lot_listed;                /* the lot widget root (0x021381f0) is in the registry, shown or
                                    * not: hidden, not destroyed, while a skipped lot's clans bid
                                    * (Auction_RunRecordChoiceLoop.c:107-117); destroyed before bidding
                                    * (:137-141), so absent while a retired round finishes */
    int value[AUCTION_CHIPS];      /* gAuctionBidderSlotTransferCounts: 1, 2, 3, 5 */
    int lane_count;
    AuctionLane lanes[AUCTION_LANES];
} AuctionSnapshot;

/* 0 unless ov004 is resident with its runtime block and only the bidding
 * overlay's own roots are up. */
int auction_read(AuctionSnapshot *s);

/* The records screen after the last round (Auction_RunProgressCounterResults):
 * ten counters, each stepping from the saved value up to this auction's
 * (Auction_HandleProgressCounterListMessage.c:82-196), against its
 * milestone (table 29 byte +0, Auction_DrawProgressCounterListItem.c:51). */
enum { AUCTION_RECORDS = 10, AUCTION_PRIZES = 6 };

typedef struct {
    int value[AUCTION_RECORDS];    /* the saved counter (AS + 2i) */
    int limit[AUCTION_RECORDS];    /* the milestone (table 29 row i byte +0) */
    int stage[AUCTION_RECORDS];    /* RT+0xd6e: 1-6 the row's step mark is up */
    int names;                     /* RT+0x8ef0 bit 0: the rows' names are shown */
    int done;                      /* RT+0xd60: every counter has arrived; A/B leaves */
    int prizes;                    /* RT+0x8d9d: a milestone unlocked prizes (X opens them) */
    int prizes_open;               /* the prizes list (Auction_HandleProgressDetailListMessage) is up */
    int award_item;                /* the item the last milestone award gave (reward 8), else 0 */
    /* the prizes list (Auction_DrawProgressDetailListItem,
     * Auction_UpdateProgressDetailText): six rows, each unlocked by its
     * own saved flag */
    int prize_cursor;              /* the list's selected row, -1 when unread */
    int prize_unlocked[AUCTION_PRIZES];
    int prize_label[AUCTION_PRIZES];   /* the row's name, or the locked label */
    int prize_detail;              /* the selected row's three-line text */
} AuctionRecords;

/* 0 unless ov004 is resident and the records list is the only screen up
 * (its own two lists and the shared hosts). */
int auction_read_records(AuctionRecords *r);

/* The hall's (ov005) info windows beside the host's lines: the entry fee,
 * the clan points left and, for a house whose flag one is set, the prize
 * for winning every lot (AuctionSub_PrepareInfoWindowsAndMessage.c:28-38). */
typedef struct {
    int fee_shown, fee;            /* AuctionSub_HandleChargeAmountWindowMessage: gAuctionChargeAmountArgument */
    int balance_shown, balance;    /* AuctionSub_HandleAvailableBalanceWindowMessage: BOARD+0x158 */
    int prize_shown, prize_item;   /* AuctionSub_HandleItemPreviewMessage: AS+0x5c[BOARD+0x3e8] */
} AuctionHallInfo;

/* 0 unless ov005 is resident with its board block. */
int auction_read_hall(AuctionHallInfo *h);

#endif
