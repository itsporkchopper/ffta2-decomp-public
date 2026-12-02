/* port/ui/read_auction.c against main RAM dumps of the auction fixture
 * (the auction row of tools/native/onescreen/fixtures.tsv: the --screens ds
 * run's ram-FRAME.bin, 4 MiB of main RAM then I/O), and against edits of
 * them that must make the reader decline. The reader calls no game
 * function. Dumps are game data: they stay under build/.
 * The auction-rounds row's dumps (ROUNDS_DUMP_DIR) cover rounds 2 and 3,
 * the records screen and the hall after; the auction-items row's
 * (ITEMS_DUMP_DIR) the prizes list and the hall's prize window; the
 * auction-exits row's (EXITS_DUMP_DIR) a skipped and a retired round.
 *   read_auction_test DUMP_DIR ROUNDS_DUMP_DIR ITEMS_DUMP_DIR EXITS_DUMP_DIR [--print] */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ram.h"
#include "read_auction.h"

static int failures, checks, printing;
#define CHECK(cond) do { checks++; if (!(cond)) { fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, #cond); failures++; } } while (0)

enum { BASE = 0x02000000, SIZE = 0x400000, OVERLAY = 0x0211c114, RT = 0x0213e0d0, REGISTRY = 0x02130fc8 };
static uint8_t ram[SIZE];

void *window_host(unsigned int a, size_t n)
{
    if (a < BASE || a - BASE > SIZE - n) {
        fprintf(stderr, "read outside main RAM at 0x%08x\n", a);
        abort();
    }
    return ram + (a - BASE);
}
int gpu2d_top_engine(void) { return 0; }

static uint32_t r32(uint32_t a) { uint32_t v; memcpy(&v, window_host(a, 4), 4); return v; }
static void w32(uint32_t a, uint32_t v) { memcpy(window_host(a, 4), &v, 4); }
static char dir[512];
static int loaded;
static int load(int frame)
{
    char path[700];
    snprintf(path, sizeof path, "%s/ram-%d.bin", dir, frame);
    FILE *f = fopen(path, "rb");
    if (!f) {
        printf("skipped frame %d: no dump %s\n", frame, path);
        return 0;
    }
    size_t n = fread(ram, 1, SIZE, f);
    fclose(f);
    if (n != SIZE) {
        printf("FAIL %s: %zu bytes\n", path, n);
        failures++;
        return 0;
    }
    loaded++;
    return 1;
}

static void print(int frame, const AuctionSnapshot *s)
{
    if (!printing)
        return;
    printf("%d: area %d lot %d holder %d round %d/%d bidding %d timer %d/%d ticks %d at %d retire %d retired %d values %d %d %d %d\n",
           frame, s->area, s->lot_item, s->holder, s->round, s->rounds, s->bidding, s->timer, s->length, s->tick_count,
           s->tick, s->retire_open, s->retired, s->value[0], s->value[1], s->value[2], s->value[3]);
    for (int i = 0; i < AUCTION_LANES; i++) {
        const AuctionLane *l = &s->lanes[i];
        printf("  lane %d active %d clan %#x points %d tokens %d %d %d %d pick %d\n", i, l->active, l->clan, l->points,
               l->tokens[0], l->tokens[1], l->tokens[2], l->tokens[3], l->pick);
    }
}

/* The lot choice: five clans for Camoa (area 2, held by clan 0x0c), round
 * 1 of 3, the clock not running. */
static void test_lot(void)
{
    if (!load(6140))
        return;
    AuctionSnapshot s;
    CHECK(auction_read(&s) == 1);
    print(6140, &s);
    CHECK(s.area == 2 && s.lot_item == 0 && s.holder == 0x0c && s.round == 0 && s.rounds == 3 && !s.bidding);
    CHECK(s.lane_count == 5 && s.lanes[0].clan == 0x20 && s.lanes[1].clan == 0x0c && s.lanes[4].clan == 0x0d);
    CHECK(!s.lanes[5].active && s.lanes[0].tokens[0] == 6 && s.lanes[0].tokens[1] == 5 && s.lanes[0].tokens[3] == 0);
    CHECK(s.value[0] == 1 && s.value[1] == 2 && s.value[2] == 3 && s.value[3] == 5);
    /* declines: the hall's overlay resident; no runtime block; a root the
     * bidding overlay does not show; a round count out of range */
    w32(OVERLAY, 5);
    CHECK(auction_read(&s) == 0);
    w32(OVERLAY, 4);
    uint32_t rt = r32(RT);
    w32(RT, 0);
    CHECK(auction_read(&s) == 0);
    w32(RT, rt);
    uint32_t root = r32(REGISTRY + 4), handler = r32(root);
    w32(root, 0x0213b74c); /* the results screen */
    CHECK(auction_read(&s) == 0);
    w32(root, handler);
    uint32_t word = r32(rt + 0x970);
    w32(rt + 0x970, word & 0x00ffffff);
    CHECK(auction_read(&s) == 0);
    w32(rt + 0x970, word);
    CHECK(auction_read(&s) == 1);
}

static void test_bidding(void)
{
    AuctionSnapshot s;
    /* the tutorial before the clock starts: six ticks laid out, no picks */
    if (load(6420)) {
        CHECK(auction_read(&s) == 1);
        print(6420, &s);
        CHECK(!s.bidding && s.timer == 0 && s.length == 1800 && s.tick_count == 6 && s.tick_frame[0] == 324);
        CHECK(s.tick_frame[5] == 1800 && s.lanes[0].pick == AUCTION_PICK_NONE);
    }
    /* mid-round: every lane's points, tokens and pick for the next tick */
    if (load(7820)) {
        CHECK(auction_read(&s) == 1);
        print(7820, &s);
        CHECK(s.bidding && s.timer == 362 && s.tick == 1 && !s.retire_open && !s.retired);
        CHECK(s.lanes[0].points == 3 && s.lanes[1].points == 4 && s.lanes[4].points == 2);
        CHECK(s.lanes[0].pick == AUCTION_PICK_SPENT && s.lanes[1].pick == 2 && s.lanes[4].pick == 0);
        CHECK(s.lanes[4].tokens[0] == 6 && s.lanes[4].tokens[1] == 4 && s.lanes[0].tokens[2] == 5);
    }
    /* the round's result: the clock has run out */
    if (load(10550)) {
        CHECK(auction_read(&s) == 1);
        print(10550, &s);
        CHECK(s.bidding && s.timer == s.length && s.lanes[1].points == 15 && s.lanes[2].tokens[1] == 0);
    }
}

static void print_records(int frame, const AuctionRecords *r)
{
    if (!printing)
        return;
    printf("%d: records names %d done %d prizes %d open %d award %d\n", frame, r->names, r->done, r->prizes,
           r->prizes_open, r->award_item);
    for (int i = 0; i < AUCTION_RECORDS; i++)
        printf("  row %d value %d limit %d stage %d\n", i, r->value[i], r->limit[i], r->stage[i]);
}

/* The auction-rounds fixture (rounds 2 and 3, the records screen with the
 * synthetic Bonuses award, the hall after): its own dumps directory. */
static void test_rounds(void)
{
    static const int limits[AUCTION_RECORDS] = {20, 20, 5, 5, 5, 10, 10, 10, 10, 20};
    AuctionSnapshot s;
    AuctionRecords r;
    AuctionHallInfo h;
    /* round 2 bidding (Targ Wood, area 3): the bidding reader, not the records */
    if (load(12000)) {
        CHECK(auction_read(&s) == 1 && s.round == 1 && s.rounds == 3 && s.bidding);
        CHECK(auction_read_records(&r) == 0 && auction_read_hall(&h) == 0);
    }
    /* counting: Bonuses already at its milestone (the poke made it 19) */
    if (load(17450)) {
        CHECK(auction_read(&s) == 0);
        CHECK(auction_read_records(&r) == 1);
        print_records(17450, &r);
        for (int i = 0; i < AUCTION_RECORDS; i++)
            CHECK(r.limit[i] == limits[i]);
        CHECK(r.names && !r.done && !r.prizes && !r.prizes_open && r.value[1] == 20 && r.value[0] == 3);
        /* declines: the hall's overlay; a root the records screen does not show */
        w32(OVERLAY, 5);
        CHECK(auction_read_records(&r) == 0);
        w32(OVERLAY, 4);
        uint32_t root = r32(REGISTRY + 4), handler = r32(root);
        w32(root, 0x02135ca4); /* the bidding field */
        CHECK(auction_read_records(&r) == 0);
        w32(root, handler);
        CHECK(auction_read_records(&r) == 1);
    }
    /* the award: Bonuses (row 1, reward 8) gives item 312 */
    if (load(17650)) {
        CHECK(auction_read_records(&r) == 1);
        print_records(17650, &r);
        CHECK(r.done && r.award_item == 312 && !r.prizes);
    }
    /* waiting for A or B: every counter in */
    if (load(17750)) {
        CHECK(auction_read_records(&r) == 1);
        print_records(17750, &r);
        static const int final[AUCTION_RECORDS] = {3, 20, 1, 0, 0, 0, 0, 6, 0, 11};
        for (int i = 0; i < AUCTION_RECORDS; i++)
            CHECK(r.value[i] == final[i]);
        CHECK(r.done && !r.prizes_open);
    }
    /* the hall after: the fee and balance windows, no prize window */
    if (load(18100)) {
        CHECK(auction_read(&s) == 0 && auction_read_records(&r) == 0);
        CHECK(auction_read_hall(&h) == 1);
        if (printing)
            printf("18100: hall fee %d/%d balance %d/%d prize %d/%d\n", h.fee_shown, h.fee, h.balance_shown,
                   h.balance, h.prize_shown, h.prize_item);
        CHECK(h.fee_shown && h.fee == 20 && h.balance_shown && h.balance == 500 && !h.prize_shown);
        w32(OVERLAY, 4);
        CHECK(auction_read_hall(&h) == 0);
    }
}

/* The auction-items fixture: the prizes list the game opens after the
 * 1st counter's prize-unlocking award (row 0: reward kind 3, saved flag
 * byte +0x9f bit 4), the hall's prize window after. */
static void test_items(void)
{
    AuctionRecords r;
    AuctionHallInfo h;
    if (load(17780)) {
        CHECK(auction_read_records(&r) == 1);
        print_records(17780, &r);
        CHECK(r.prizes && r.prizes_open && r.prize_cursor == 0 && r.prize_detail == 44088);
        CHECK(r.prize_unlocked[0] && r.prize_label[0] == 7139);
        for (int i = 1; i < AUCTION_PRIZES; i++)
            CHECK(!r.prize_unlocked[i] && r.prize_label[i] == 16025);
    }
    /* the prizes list closed (B), the records waiting with its button */
    if (load(17920)) {
        CHECK(auction_read_records(&r) == 1);
        CHECK(r.prizes && !r.prizes_open && r.done);
    }
    if (load(18300)) {
        CHECK(auction_read_hall(&h) == 1);
        CHECK(h.fee_shown && h.balance_shown && h.prize_shown && h.prize_item == 321);
    }
}

/* The auction-exits fixture: round 2 skipped (its lot widget hidden, not
 * destroyed), round 3 retired (the lot widget destroyed before bidding). */
static void test_exits(void)
{
    AuctionSnapshot s;
    if (load(11100)) {
        CHECK(auction_read(&s) == 1);
        print(11100, &s);
        CHECK(s.round == 1 && s.retired && s.lot_listed && !s.retire_open);
    }
    if (load(13160)) {
        CHECK(auction_read(&s) == 1);
        CHECK(s.round == 2 && s.retire_open && !s.retired && !s.lot_listed);
    }
    if (load(13310)) {
        CHECK(auction_read(&s) == 1);
        print(13310, &s);
        CHECK(s.round == 2 && s.retired && !s.lot_listed && !s.retire_open);
    }
}

int main(int argc, char **argv)
{
    if (argc < 5) {
        fprintf(stderr, "usage: read_auction_test DUMP_DIR ROUNDS_DUMP_DIR ITEMS_DUMP_DIR EXITS_DUMP_DIR [--print]\n");
        return 2;
    }
    snprintf(dir, sizeof dir, "%s", argv[1]);
    printing = argc > 5 && !strcmp(argv[5], "--print");
    test_lot();
    test_bidding();
    snprintf(dir, sizeof dir, "%s", argv[2]);
    test_rounds();
    snprintf(dir, sizeof dir, "%s", argv[3]);
    test_items();
    snprintf(dir, sizeof dir, "%s", argv[4]);
    test_exits();
    if (!loaded)
        fprintf(stderr, "read_auction_test: SKIPPED: no dumps in %s (run sh tools/native/onescreen_goldens.sh)\n", dir);
    printf("read_auction_test: %d dumps, %d checks, %d failures\n", loaded, checks, failures);
    return failures != 0;
}
