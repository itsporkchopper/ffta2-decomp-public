#include "read_auction.h"

#include <stdint.h>
#include <string.h>

#include "ram.h"

/* docs/native/views/remaining.md section 2 "RAM anchors". ov004 and ov005
 * share one address range: RT is valid only while ov004 is resident. */
enum {
    LOADED_OVERLAY = 0x0211c114,   /* gLoadedOverlayId */
    AUCTION_RT = 0x0213e0d0,       /* gAuction + 8 (ov004) */
    RT_SIZE = 0x8ef4,
    AREA = 0x021318a6,             /* gAuctionSelectedAreaId, s8 */
    CHIP_COUNTS = 0x021318ac,      /* gAuctionFirstBidderSlotValue0: u8 [6][8] */
    CHIP_VALUES = 0x0213dd80,      /* gAuctionBidderSlotTransferCounts (ov004) */
    AUCTION_SAVE = 0x0212da8c,     /* gMainSaveBlock + 0x29ec */
    BYTE_VARS = 0x0212d834,        /* gMainSaveBlock + 0x2794 */
};

/* The bidding overlay's roots (registry dumps of the release-auction
 * fixture): the field and its companion, the lot widgets. */
static const uint32_t auction_roots[] = {
    0x02135ca4, /* bidding field */
    0x02136420, /* field companion (bidding scene) */
    0x021381f0, /* lot widgets */
    0x02138288,
    0x0213864c,
};

static uint32_t root_visible(uint32_t handler);
static int root_listed(uint32_t handler);

int auction_read(AuctionSnapshot *s)
{
    memset(s, 0, sizeof *s);
    if (ui_read32(LOADED_OVERLAY) != 4)
        return 0;
    uint32_t rt = ui_read32(AUCTION_RT);
    if (!ui_in_main_ram(rt, RT_SIZE))
        return 0;
    if (!ui_roots_only(auction_roots, sizeof auction_roots / sizeof *auction_roots, 0))
        return 0;
    int rounds = ui_read8(rt + 0x973), round = (signed char)ui_read8(rt + 0x972);
    if (rounds < 1 || rounds > 8 || round < 0 || round >= rounds)
        return 0;
    s->round = round;
    s->rounds = rounds;
    s->area = (signed char)ui_read8(AREA);
    if (s->area > 0 && s->area < 32) {
        s->lot_item = ui_read16(AUCTION_SAVE + 0x2c + 2 * (uint32_t)s->area);
        s->holder = ui_read8(BYTE_VARS + 0xa9 + (uint32_t)s->area);
    }
    s->bidding = ui_read8(rt + 0x96f);
    s->timer = (int)ui_read32(rt + 0x60);
    s->length = (int)ui_read32(rt + 0x64);
    s->tick_count = (int)ui_read32(rt + 0xcc);
    if (s->tick_count < 0 || s->tick_count > AUCTION_TICKS)
        s->tick_count = 0;
    s->tick = (signed char)ui_read8(rt + 0x96d);
    for (int i = 0; i < s->tick_count; i++)
        s->tick_frame[i] = (int)ui_read32(rt + 0xd0 + 4 * (uint32_t)i);
    s->retire_open = ui_read32(rt + 0x9a0) != 0;
    s->retired = ui_read32(rt + 0x9f0) != 0;
    s->lot_listed = root_listed(0x021381f0);
    for (int k = 0; k < AUCTION_CHIPS; k++)
        s->value[k] = ui_read8(CHIP_VALUES + (uint32_t)k);
    for (int i = 0; i < AUCTION_LANES; i++) {
        uint32_t lane = rt + 0x114 + 0x118 * (uint32_t)i;
        AuctionLane *l = &s->lanes[i];
        l->active = ui_read8(lane + 0x10);
        l->points = ui_read8(lane + 0x12);
        l->clan = ui_read8(lane + 0x13);
        for (int k = 0; k < AUCTION_CHIPS; k++)
            l->tokens[k] = ui_read8(CHIP_COUNTS + 8 * (uint32_t)i + (uint32_t)k);
        l->pick = (int)ui_read32(rt + 0x68 + 4 * (uint32_t)i);
        if (l->active)
            s->lane_count = i + 1;
    }
    return 1;
}

enum {
    REGISTRY = 0x02130fc8,         /* gUiObjectRegistry: 0x1c roots (ram.c) */
    RECORD_LIST = 0x0213b74c,      /* Auction_HandleProgressCounterListMessage (o4sym:139) */
    PRIZE_LIST = 0x0213b380,       /* Auction_HandleProgressDetailListMessage (o4sym:137) */
    AUCTION_SUB = 0x02138dc0,      /* gAuctionSub (ov005): BOARD, heap 0x994 */
    BOARD_SIZE = 0x994,
    FEE_WINDOW = 0x0213430c,       /* AuctionSub_HandleChargeAmountWindowMessage (o5sym:21) */
    BALANCE_WINDOW = 0x021343f4,   /* AuctionSub_HandleAvailableBalanceWindowMessage (o5sym:22) */
    PRIZE_WINDOW = 0x021341ac,     /* AuctionSub_HandleItemPreviewMessage (o5sym:20) */
    CHARGE_AMOUNT = 0x02131cd8,    /* gAuctionChargeAmountArgument (sym:8284) */
    AWARD_LABEL = 0x02131cc4,      /* gAuctionThresholdLabelMessageId (sym:8278): 7128 + the milestone's row */
};

/* a visible root UiObj with this handler (include/ui_object.h: handler +0,
 * flags +0x78 bit 2 visible), or 0 */
static uint32_t root_visible(uint32_t handler)
{
    for (int i = 0; i < 0x1c; i++) {
        uint32_t object = ui_read32(REGISTRY + 4 * (uint32_t)i);
        if (ui_in_main_ram(object, 0x7c) && (ui_read32(object + 0x78) & 4) && (ui_read32(object) & ~1u) == handler)
            return object;
    }
    return 0;
}

/* a root UiObj with this handler, visible or not */
static int root_listed(uint32_t handler)
{
    for (int i = 0; i < 0x1c; i++) {
        uint32_t object = ui_read32(REGISTRY + 4 * (uint32_t)i);
        if (ui_in_main_ram(object, 0x7c) && (ui_read32(object) & ~1u) == handler)
            return 1;
    }
    return 0;
}

/* The prizes list's rows: row i is unlocked by saved flag byte / bit
 * (AS+0x9c + byte), and then shows label (else 16025) and detail 44088 + i
 * (else 44094 + i) (Auction_DrawProgressDetailListItem.c:32-39;
 * Auction_UpdateProgressDetailText.c:28-35). Rows 0 and 1 take the bits
 * of reward kinds 3 and 2 (Auction_ProcessProgressThresholdEvents.c:96-120). */
static const struct { uint8_t byte, bit; uint16_t label; } prize_rows[AUCTION_PRIZES] = {
    {3, 0x10, 0x1be3}, {3, 0x08, 0x1be2}, {3, 0x20, 0x1be4}, {3, 0x40, 0x1be5}, {3, 0x80, 0x1be6}, {4, 0x01, 0x1be7},
};

static void read_prizes(AuctionRecords *r, uint32_t window)
{
    for (int i = 0; i < AUCTION_PRIZES; i++) {
        r->prize_unlocked[i] = (ui_read8(AUCTION_SAVE + 0x9c + prize_rows[i].byte) & prize_rows[i].bit) != 0;
        r->prize_label[i] = r->prize_unlocked[i] ? prize_rows[i].label : 0x3e99;
    }
    /* the window's UiList at +0x7c: the selected item is columnCount *
     * (scrollRow + cursorRow) + scrollColumn + cursorColumn (include/ui_list.h) */
    r->prize_cursor = -1;
    uint32_t list = window ? ui_read32(window + 0x7c) : 0;
    if (!ui_in_main_ram(list, 0xcc))
        return;
    int columns = (int16_t)ui_read16(list + 0x9e);
    int at = columns * ((int16_t)ui_read16(list + 0xa6) + (int16_t)ui_read16(list + 0xa4)) +
             (int16_t)ui_read16(list + 0xa8) + (int16_t)ui_read16(list + 0xa2);
    if (at < 0 || at >= AUCTION_PRIZES)
        return;
    r->prize_cursor = at;
    r->prize_detail = (r->prize_unlocked[at] ? 0xac38 : 0xac3e) + at;
}

int auction_read_records(AuctionRecords *r)
{
    static const uint32_t roots[] = {RECORD_LIST, PRIZE_LIST};
    memset(r, 0, sizeof *r);
    if (ui_read32(LOADED_OVERLAY) != 4)
        return 0;
    uint32_t rt = ui_read32(AUCTION_RT);
    if (!ui_in_main_ram(rt, RT_SIZE) || !ui_roots_only(roots, 2, RECORD_LIST))
        return 0;
    uint32_t limits = ui_read32(rt + 0x95c); /* progressCounterData, table 29 (auction_state.h) */
    if (!ui_in_main_ram(limits, 4 * AUCTION_RECORDS))
        return 0;
    for (int i = 0; i < AUCTION_RECORDS; i++) {
        r->value[i] = ui_read16(AUCTION_SAVE + 2 * (uint32_t)i);
        r->limit[i] = ui_read8(limits + 4 * (uint32_t)i);
        r->stage[i] = (signed char)ui_read8(rt + 0xd6e + (uint32_t)i);
    }
    r->names = ui_read32(rt + 0x8ef0) & 1;
    r->done = ui_read8(rt + 0xd60) != 0;
    r->prizes = ui_read8(rt + 0x8d9d) != 0;
    uint32_t prize_window = root_visible(PRIZE_LIST);
    r->prizes_open = prize_window != 0;
    read_prizes(r, prize_window);
    /* the award being shown: its row's reward 8 is an item (u16 +2,
     * Auction_ProcessProgressThresholdEvents.c:147-152, :163) */
    int row = (int)ui_read32(AWARD_LABEL) - 7128;
    if (row >= 0 && row < AUCTION_RECORDS && ui_read8(limits + 4 * (uint32_t)row + 1) == 8)
        r->award_item = ui_read16(limits + 4 * (uint32_t)row + 2);
    return 1;
}

int auction_read_hall(AuctionHallInfo *h)
{
    memset(h, 0, sizeof *h);
    if (ui_read32(LOADED_OVERLAY) != 5)
        return 0;
    uint32_t board = ui_read32(AUCTION_SUB);
    if (!ui_in_main_ram(board, BOARD_SIZE))
        return 0;
    h->fee_shown = root_visible(FEE_WINDOW) != 0;
    h->fee = (int)ui_read32(CHARGE_AMOUNT);
    h->balance_shown = root_visible(BALANCE_WINDOW) != 0;
    h->balance = (int)ui_read32(board + 0x158);
    h->prize_shown = root_visible(PRIZE_WINDOW) != 0;
    int group = (int)ui_read32(board + 0x3e8);
    if (group >= 0 && group < 8)
        h->prize_item = ui_read16(AUCTION_SAVE + 0x5c + 2 * (uint32_t)group);
    return 1;
}
