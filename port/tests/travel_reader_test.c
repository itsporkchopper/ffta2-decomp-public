/* The Travel and Clan hub readers (port/ui/read_travel.c, read_clan.c)
 * against main-RAM dumps (--ram-dump) of the stock-map-quests clan-menu
 * fixture, through port/ui/ram.c over a fake window_host. Expected values
 * are read off the DS screenshots of the same frames (Targ Wood, 20th of
 * Goldsun, 1050 gil, 2 CP, the clan menu's disabled rows).
 *   travel_reader_test DIR [ROM]   DIR holds ram-FRAME.bin */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "read_battle.h"
#include "read_clan.h"
#include "read_dispatch.h"
#include "read_mapfx.h"
#include "efx_art.h"
#include "read_pub.h"
#include "read_report.h"
#include "read_travel.h"
#include "romfs.h"
#include "text.h"

/* port/runtime/window.h and gpu2d.h, which port/ui/ram.c reads through */
void *window_host(unsigned int r, size_t size);
int gpu2d_top_engine(void);

static int failures;
#define CHECK(cond) do { if (!(cond)) { fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, #cond); failures++; } } while (0)

enum { BASE = 0x02000000, SIZE = 0x400000 };
static unsigned char ram[SIZE];

void *window_host(unsigned int r, size_t size)
{
    if (r < BASE || r - BASE > SIZE - size) {
        fprintf(stderr, "read outside main RAM at 0x%08x\n", r);
        abort();
    }
    return ram + (r - BASE);
}
int gpu2d_top_engine(void) { return 1; }
/* read_battle.c (the map's dispatch EXP cards) and the kit it links with */
const unsigned char *card_rom(unsigned int *size);
uint32_t battle_unit_data(uint32_t unit, int property);
const unsigned char *card_rom(unsigned int *size) { *size = 0; return NULL; }
uint32_t battle_unit_data(uint32_t unit, int property) { (void)unit; (void)property; return 0; }

static int load_path(const char *path);

static int load(const char *dir, int frame)
{
    char path[512];
    snprintf(path, sizeof path, "%s/ram-%d.bin", dir, frame);
    return load_path(path);
}

static int load_named(const char *dir, const char *name)
{
    char path[512];
    snprintf(path, sizeof path, "%s/%s.bin", dir, name);
    return load_path(path);
}

static int load_path(const char *path)
{
    FILE *f = fopen(path, "rb");
    if (!f) {
        fprintf(stderr, "missing %s\n", path);
        failures++;
        return 0;
    }
    size_t n = fread(ram, 1, SIZE, f);
    fclose(f);
    if (n != SIZE) {
        fprintf(stderr, "short %s\n", path);
        failures++;
        return 0;
    }
    return 1;
}

static const int jumps[11] = {1, 2, 3, 4, 6, 7, 5, 8, 9, 15, 16};

/* Line I of message M: its bytes up to the first line end, as read_line keeps them. */
static int same_line(const TravelLine *line, int message, int index)
{
    int length = 0;
    const unsigned char *m = text_message(message / 1000, message % 1000, &length);
    if (!m)
        return -1;   /* no ROM */
    int at = 0;
    for (int l = 0; l < index && at < length; at++) {
        unsigned int b = m[at];
        if ((b & 0xc0) == 0xc0) {
            unsigned int code = b & 0x1f;
            at++;
            if (code == 0 || code == 1 || code == 8)
                l++;
        }
    }
    return length - at >= line->length && memcmp(m + at, line->bytes, (size_t)line->length) == 0;
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "usage: travel_reader_test DIR [ROM]\n");
        return 2;
    }
    const char *dir = argv[1];
    int rom = 0;
    if (argc > 2) {
        FILE *f = fopen(argv[2], "rb");
        static unsigned char *image;
        long size = 0;
        if (f && fseek(f, 0, SEEK_END) == 0 && (size = ftell(f)) > 0 && fseek(f, 0, SEEK_SET) == 0 &&
            (image = malloc((size_t)size)) && fread(image, 1, (size_t)size, f) == (size_t)size)
            rom = romfs_open(image, (unsigned int)size) == 0;
        if (f)
            fclose(f);
    }
    TravelSnapshot t;
    ClanSnapshot c;

    /* 3000: the world map, cursor on Targ Wood (area 1), where the party is */
    if (load(dir, 3000)) {
        CHECK(travel_read(&t) == 1);
        CHECK(t.mode == TRAVEL_WORLD);
        CHECK(t.cursor_area == 1 && t.current_area == 1);
        CHECK(t.calendar == 140);   /* 20th of Goldsun */
        CHECK(t.gil == 1050 && t.cp == 2);
        CHECK(t.jump_count == 11 && t.jump_index == 0);
        for (int i = 0; i < 11; i++)
            CHECK(t.jump[i] == jumps[i]);
        CHECK(t.area_enabled[1] && t.area_enabled[2]);
        CHECK(t.button_visible);
        CHECK(t.cursor_drawn && t.cursor_x == 240 && t.cursor_y == 212);
        CHECK(t.scroll_x == 48 && t.scroll_y == 106);
        /* the area panel: "Birdsong fills this peaceful forest." */
        CHECK(t.area_panel_shown);
        CHECK(t.area_text[0].length > 0 && t.area_text[1].length > 0);
        if (rom) {
            CHECK(same_line(&t.area_text[0], 32001, 0) == 1);
            CHECK(same_line(&t.area_text[1], 32001, 1) == 1);
        }
        CHECK(clan_read(&c) == 0);
    }
    /* 3400: R moved the cursor to Camoa (area 2), the shortcut list's second */
    if (load(dir, 3400)) {
        CHECK(travel_read(&t) == 1);
        CHECK(t.mode == TRAVEL_WORLD && t.cursor_area == 2 && t.jump_index == 1 && t.current_area == 1);
        if (rom)
            CHECK(same_line(&t.area_text[0], 32002, 0) == 1);
    }
    /* 3720: zooming into Targ Wood (opacity halfway) */
    if (load(dir, 3720)) {
        CHECK(travel_read(&t) == 1);
        CHECK(t.mode == TRAVEL_AREA && t.opacity == 15);
    }
    /* 4200: the area view of Targ Wood: six places, the cursor on Targ Wood (node 2) */
    if (load(dir, 4200)) {
        CHECK(travel_read(&t) == 1);
        CHECK(t.mode == TRAVEL_AREA && t.opacity == 31);
        CHECK(t.node_count == 6 && t.first_node == 1);
        CHECK(t.nodes[1].x == 43 && t.nodes[1].y == 14 && t.nodes[1].node == 2);
        CHECK(t.cursor_node == 2 && t.info_node == 2 && t.current_node == 2);
        CHECK(t.node_panel_shown && t.node_text[0].length > 0);
        if (rom)
            CHECK(same_line(&t.node_text[0], 33002, 0) == 1);
    }
    /* 4400: the X main menu is open over the area (the button hides) */
    if (load(dir, 4400)) {
        CHECK(travel_read(&t) == 1);
        CHECK(t.mode == TRAVEL_AREA && !t.button_visible);
    }
    /* 4600: the clan menu is loading: neither view's state */
    if (load(dir, 4600)) {
        CHECK(travel_read(&t) == 0);
        CHECK(clan_read(&c) == 0);
    }
    /* 5150: the clan menu: Quest List, ??? (Clan Territory) and Clan Primer
     * disabled; the cursor on Quest List; the card up */
    if (load(dir, 5150)) {
        CHECK(travel_read(&t) == 0);
        CHECK(clan_read(&c) == 1);
        CHECK(c.count == 7 && c.cursor == 0 && c.card_shown);
        static const int enabled[7] = {0, 1, 0, 0, 1, 1, 1};
        for (int i = 0; i < 7; i++)
            CHECK(c.code[i] == i && c.enabled[i] == enabled[i]);
        CHECK(clan_row_message(&c, 2) == 17078 && clan_row_message(&c, 4) == 17075);
        CHECK(c.gil == 1050 && c.cp == 2 && c.calendar == 140);
        /* the card as the DS draws it (clan-menu-ds.png): Gully, talents
         * 04 03 03 05, 6 members, 0 dispatched, 0 areas, 0/15 accepted,
         * 1 completed */
        ClanCard card;
        clan_card_read(&card);
        CHECK(card.name_length == 5 && card.title == 0);
        CHECK(card.talent[0] == 4 && card.talent[1] == 3 && card.talent[2] == 3 && card.talent[3] == 5);
        CHECK(card.members == 6 && card.dispatched == 0 && card.areas == 0);
        CHECK(card.accepted == 0 && card.completed == 1 && card.cp == 2 && card.gil == 1050);
        /* the loot the Loot screen lists (Gikhet Lead, Faren Pollen: 2 each) */
        CHECK(clan_owned_count(477) == 2 && clan_owned_count(565) == 2 && clan_owned_count(1) == 1);
    }
    /* the pub (quest-journal dumps of the gated quest movie, when given):
     * the Quest Roster's New tab holds "A Paw Full of Feathers" (quest 2),
     * rank 2, no days; the detail page is not the list */
    PubSnapshot p;
    if (argc > 3 && load_named(argv[3], "library-before")) {
        CHECK(pub_read(&p) == 1);
        CHECK(p.choice == 1 && p.preset == 1 && p.sort_view == 1);
        CHECK(p.tab_count == 3 && p.tab == 0);
        CHECK(p.tab_type[0] == 1 && p.tab_type[1] == 2 && p.tab_type[2] == 3);
        CHECK(p.count == 1 && p.selected == 0 && p.rows[0].quest == 2);
        CHECK(p.rows[0].rank == 2 && p.rows[0].days == 0);
        CHECK(pub_tab_message(p.tab_type[0]) == 17006 && pub_sort_message(p.sort_view) == 17013);
        CHECK(travel_read(&t) == 0 && clan_read(&c) == 0);
    }
    if (argc > 3 && load_named(argv[3], "library-second-tab")) {
        CHECK(pub_read(&p) == 1);
        CHECK(p.tab == 1 && p.count == 0);
    }
    if (argc > 3 && load_named(argv[3], "brief"))
        CHECK(pub_read(&p) == 0);
    /* the quest movie's pub and result popup (physical frames of the gated
     * quest movie, when given): */
    const char *movie = argc > 4 ? argv[4] : NULL;
    PubSheet sh;
    /* 40000: Stranger in the Woods' result over the map: 250 gil, Gikhet
     * Lead x2, Faren Pollen x2, 2 CP, 80 AP, Negotiation and Adaptability +1 */
    if (movie && load(movie, 40000)) {
        CHECK(travel_read(&t) == 1);
        CHECK(t.result_sequence && t.result.shown && t.result.state == 4 && t.result.quest == 1);
        CHECK(t.result.gil == 250 && t.result.cp == 2 && t.result.ap == 8 && !t.result.mastered);
        CHECK(t.result.item_count == 2 && t.result.item[0] == 477 && t.result.quantity[0] == 2);
        CHECK(t.result.item[1] == 565 && t.result.quantity[1] == 2);
        CHECK(t.result.talent_delta[0] == 1 && t.result.talent_delta[1] == 0 && t.result.talent_delta[2] == 0 &&
              t.result.talent_delta[3] == 1);
    }
    /* 50200: an event in the pub before its flow; 51320: the greeting and
     * the pub menu; 52200: the fee line: the room and its windows */
    if (movie && load(movie, 50200))
        CHECK(pub_mode() == PUB_TALK);
    if (movie && load(movie, 51320))
        CHECK(pub_mode() == PUB_TALK && pub_sheet_read(&sh) == 0);
    if (movie && load(movie, 52200))
        CHECK(pub_mode() == PUB_TALK);
    if (movie && load(movie, 51360))
    {
        CHECK(pub_mode() == PUB_LIST && pub_read(&p) == 1 && p.rows[0].quest == 2);
        /* the fee column reads 100 */
        CHECK(pub_fee(2, 0) == 100 && pub_fee(2, 1) == 100);
    }
    /* 51450 (the accept question up) and 52000: A Paw Full of Feathers,
     * rank 2, page 1 of 4: the briefing's four rows */
    static const char *frames[2] = {"51450", "52000"};
    for (int i = 0; i < 2; i++) {
        char name[32];
        snprintf(name, sizeof name, "ram-%s", frames[i]);
        if (!movie || !load_named(movie, name))
            continue;
        CHECK(pub_mode() == PUB_SHEET && pub_read(&p) == 0);
        CHECK(pub_sheet_read(&sh) == 1);
        CHECK(sh.quest == 2 && sh.rank == 2 && sh.page == 0 && sh.page_count == 4);
        CHECK(sh.segment_count == 4 && sh.segments[0].length > 0 && sh.segments[3].length > 0);
        /* the rewards page's rows (quest-rewards-ds.png: 1050 Gil, Snake
         * Skin 2, Tiny Mushrooms 2, Fresh Water 4) */
        CHECK(sh.reward_count == 4 && sh.reward_kind[0] == 0 && sh.reward_gil == 1050);
        CHECK(sh.reward_message[1] == 11489 && sh.reward_value[1] == 2 && sh.reward_message[3] == 11606 &&
              sh.reward_value[3] == 4);
        /* the dispatch page: Destination: Targ Wood, five empty slots */
        CHECK(sh.preview_count == 1 && sh.preview_area[0] == 4001 && sh.preview_slots[0] == 5 && sh.preview_units[0] == 0);
    }
    /* the camoa fixture (Camoa's pub, the map, the clan menu's lists):
     * values read off its DS screenshots */
    const char *camoa = argc > 5 ? argv[5] : NULL;
    if (camoa && load(camoa, 4750)) {
        /* a tutorial line over the clan trials (flow state 0x14): the list,
         * nine trials, CP for the fee column, no sort views */
        CHECK(pub_mode() == PUB_LIST && pub_read(&p) == 1);
        CHECK(p.preset == 3 && p.tab_type[p.tab] == 6 && p.count == 9 && p.sort_view == 0);
        CHECK(pub_fee_header_rect(6) == 0x46 && pub_fee_header_rect(1) == 12 && pub_fee_header_rect(0) < 0);
    }
    if (camoa && load(camoa, 5012))
        CHECK(pub_mode() == PUB_HOLD && pub_read(&p) == 0 && pub_sheet_read(&sh) == 0);
    if (camoa && load(camoa, 5450)) {
        /* the rumors: u8 ids, rows 8000 + id ("Was that a...chocobo?" first) */
        CHECK(pub_read(&p) == 1 && p.preset == 0 && p.tab_type[0] == 0 && p.count == 21);
        CHECK(p.rows[0].message == 8000 && p.selected == 0 && p.sort_view == 2);
    }
    if (camoa && load(camoa, 5650)) {
        /* its sheet: one page, the title, eight rows, from the first */
        CHECK(pub_mode() == PUB_SHEET && pub_sheet_read(&sh) == 1);
        CHECK(sh.kind == 0 && sh.title == 8000 && sh.page_count == 1 && sh.segment_count == 8 && sh.scroll == 0);
    }
    if (camoa && load(camoa, 7310)) {
        /* the map built, nothing shown yet */
        CHECK(travel_read(&t) == 1 && t.mode == TRAVEL_HIDDEN && t.current_area == 2 && t.gil == 950);
    }
    if (camoa && load(camoa, 7800))
        CHECK(clan_hold() == 1 && clan_read(&c) == 0 && clan_list_read(&p) == 0);
    if (camoa && load(camoa, 8250)) {
        /* Quest List: the accepted tab with A Paw Full of Feathers */
        CHECK(clan_list_read(&p) == 1 && p.clan && p.choice == 0 && p.preset == 2);
        CHECK(p.tab_count == 2 && p.tab_type[0] == 4 && p.count == 1 && p.rows[0].quest == 2 && p.rows[0].rank == 2);
    }
    if (camoa && load(camoa, 8450))
        CHECK(clan_sheet_read(&sh) == 1 && sh.quest == 2 && sh.page == 1 && sh.page_count == 4 && sh.talents[0] == 0);
    if (camoa && load(camoa, 9150)) {
        /* Clan Primer: notices and rumors, the rumors tab chosen */
        CHECK(clan_list_read(&p) == 1 && p.choice == 3 && p.preset == 5 && p.tab == 1 && p.tab_type[1] == 0);
        CHECK(p.count == 1 && p.rows[0].message == 8000);
    }
    if (camoa && load(camoa, 9250))
        CHECK(clan_sheet_read(&sh) == 1 && sh.kind == 0 && sh.title == 8000 && sh.segment_count == 8);
    /* the map's effect sprites (read_mapfx.c) at 3400: the cursor over
     * Camoa (map 194,187; sprite 5, no sequence) and the party marker in
     * Targ Wood (240,212; sprite 1, sequence 7, entry 1) */
    static MapSprite fx[MAPFX_MAX];
    if (load(dir, 3400)) {
        int n = mapfx_read(0, fx, MAPFX_MAX), cursor = -1, marker = -1;
        for (int i = 0; i < n; i++) {
            if (fx[i].kind == MAPFX_CURSOR) cursor = i;
            if (fx[i].kind == MAPFX_MARKER) marker = i;
        }
        CHECK(cursor >= 0 && fx[cursor].x == 194 && fx[cursor].y == 187 && fx[cursor].sprite == 5 && fx[cursor].sequence == 0);
        /* the frame from the tick (resource flags 0x803: evaluation index 2
         * >> 1), past sprite 5's one frame: the last, as the game clamps */
        CHECK(cursor >= 0 && fx[cursor].frame == 1 && fx[cursor].loop == 0 && fx[cursor].dx == 0 && fx[cursor].dy == 51);
        CHECK(marker >= 0 && fx[marker].x == 240 && fx[marker].y == 212 && fx[marker].sprite == 1 && fx[marker].sequence == 7);
        CHECK(marker >= 0 && fx[marker].playback[0] == 1 && fx[marker].playback[1] == 0 && fx[marker].mirror == 0);
    }
    if (rom) {
        /* the art (tools/ffta2efx.py frames 604.1): sprite 5 frame 0 is
         * texels (0,0)-(16,28), origin 8,28; sprite 1 frame 18 is
         * (48,64)-(72,96), origin 12,24; sequence 7 entry 1 shows frame 19 */
        EfxFrame f;
        CHECK(efx_worldmap_frame(5, 1, 0, 0, &f) == 0 && f.count == 1 && f.parts[0].src.x == 0 && f.parts[0].src.w == 16 &&
              f.parts[0].src.h == 28 && f.parts[0].ax == 8 && f.parts[0].ay == 28 && f.parts[0].image->w == 16);
        CHECK(efx_worldmap_frame(1, 18, 0, 0, &f) == 0 && f.parts[0].src.x == 48 && f.parts[0].src.y == 64 && f.parts[0].ax == 12 &&
              f.parts[0].ay == 24);
        CHECK(efx_worldmap_frame(1, 18, 0, 1, &f) == 0 && f.parts[0].src.x == 128 - 72 && f.parts[0].ax == 24 - 12);
        CHECK(efx_worldmap_frame(1, 42, 1, 0, &f) == 0 && f.parts[0].src.x == 48 && f.parts[0].src.y == 64); /* 42 % 24 */
        CHECK(efx_worldmap_frame(99, 0, 0, 0, &f) != 0);
        int frame = -1, ox = 1, oy = 1;
        static const int walking[4] = {1, 0, 0, 0}, held[4] = {1, 0, 0, 0}, gone[4] = {1, 0, 0, 2};
        CHECK(efx_worldmap_sequence(7, walking, &frame, &ox, &oy) == 0 && frame == 19 && ox == 0 && oy == 0);
        /* past sequence 12's one entry (the area view's sprite 10 at 4200):
         * end mode 0 holds the last shown entry, 2 shows nothing */
        CHECK(efx_worldmap_sequence(12, held, &frame, &ox, &oy) == 0 && frame == 1);
        CHECK(efx_worldmap_sequence(12, gone, &frame, &ox, &oy) != 0);
    }
    /* the dispatch fixture (fixtures.tsv "dispatch"): Komodo Departure
     * (quest 481), one destination (The Bisga Greenlands, 4004) of six */
    const char *dispatch = argc > 6 ? argv[6] : NULL;
    static DispatchSnapshot d;
    static BattleSnapshot strip;
    if (dispatch && load(dispatch, 7500)) {
        /* the destination list, no lead, no Dispatch row */
        CHECK(dispatch_read(&d) == 1 && d.state == 5 && d.quest == 481 && d.count == 1 && d.lists == 1);
        CHECK(d.entries[0].area_message == 4004 && d.entries[0].size == 6 && d.entries[0].units == 0 &&
              d.entries[0].slot_unit[0] == 0 && d.cursor == 0 && d.dispatch_row == 0 && d.header == 0);
    }
    if (dispatch && load(dispatch, 8100)) {
        /* the formation: the header, the strip's five candidates (Hiero
         * first and selected), Place Unit (9180) live */
        CHECK(dispatch_read(&d) == 1 && d.state == 3 && d.header == 1 && d.lists == 0 && d.header_index == 0);
        CHECK(battle_read_dispatch_strip(&strip) == 1 && strip.roster_count == 5 && strip.roster_selected == 0);
        int place = 0;
        for (int i = 0; i < strip.panel_count; i++)
            place |= strip.panel_message[i] == 9180 && strip.panel_live[i];
        CHECK(place && strip.roster[0].address == 0x0212b23c && strip.roster[0].level == 2);
    }
    if (dispatch && load(dispatch, 8600)) {
        /* the party: Hiero the lead, Dakote; the stored evaluation codes
         * (lead 2, member 3) and result 4; the Dispatch row focused */
        CHECK(dispatch_read(&d) == 1 && d.state == 5 && d.entries[0].units == 2);
        CHECK(d.entries[0].slot_unit[0] == 0x0212b23c && d.entries[0].slot_unit[1] == 0x0212b358);
        CHECK(d.entries[0].lead_code == 2 && d.entries[0].slot_code[1] == 3 && d.entries[0].result == 4);
        CHECK(d.dispatch_row == 1 && d.dispatch_focus == 1);
        /* the top screen's carousel stays in the strip's mode 2 over the list */
        CHECK(battle_read_dispatch_strip(&strip) == 1 && strip.roster_count == 5);
    }
    /* the clan-report fixture: one completed quest (1, Stranger in the
     * Woods) at cell 0 */
    const char *report_dir = argc > 7 ? argv[7] : NULL;
    static ReportSnapshot r;
    if (report_dir && load(report_dir, 5205))
        CHECK(report_read(&r) == 1 && r.ready == 0 && r.state == 14);
    if (report_dir && load(report_dir, 5250)) {
        CHECK(report_read(&r) == 1 && r.ready == 1 && r.selected == 0 && r.quest[0] == 1 && r.quest[1] == REPORT_EMPTY);
        CHECK(report_variant(r.flags[0] & 15) == 5 && (r.flags[0] & 0x20) && r.rank == 1);
        CHECK(r.strip_quest == 1 && r.reward_count == 2 && r.reward_message[0] == 11477 && r.reward_item[1] == 565);
        CHECK(clan_read(&c) == 0 && clan_sheet_read(&sh) == 0);
    }
    if (report_dir && load(report_dir, 5550))
        CHECK(report_read(&r) == 1 && r.selected == 1 && r.strip_quest == REPORT_EMPTY && r.help_open == 0);
    if (report_dir && load(report_dir, 5720)) {
        /* the quest's sheet over the grid */
        CHECK(report_read(&r) == 0 && clan_sheet_read(&sh) == 1 && sh.row == 1 && sh.quest == 1);
    }
    if (failures) {
        fprintf(stderr, "travel_reader_test: %d failures\n", failures);
        return 1;
    }
    printf("travel_reader_test: ok%s\n", rom ? "" : " (no ROM: text checks skipped)");
    return 0;
}
