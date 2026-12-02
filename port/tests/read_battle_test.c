/* port/ui/read_battle.c against main RAM dumps of the quest movie's first
 * battle (the battle row of tools/native/onescreen/fixtures.tsv: the
 * --screens ds run's ram-FRAME.bin, 4 MiB of main RAM then I/O, physical
 * frames under --by-counter with the quest card gates), and against edits
 * of them that must make the reader decline. The game getter
 * battle_unit_data is stubbed. Dumps are game data: they stay under build/.
 *   read_battle_test DUMP_DIR [--print] */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ram.h"
#include "read_battle.h"

static int failures, checks, printing;
#define CHECK(cond) do { checks++; if (!(cond)) { fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, #cond); failures++; } } while (0)

enum { BASE = 0x02000000, SIZE = 0x400000 };
static uint8_t ram[SIZE];

/* ram.c's reads go through window_host; main RAM only. */
void *window_host(unsigned int a, size_t n)
{
    if (a < BASE || a - BASE > SIZE - n) {
        fprintf(stderr, "read outside main RAM at 0x%08x\n", a);
        abort();
    }
    return ram + (a - BASE);
}
int gpu2d_top_engine(void) { return 0; }
const unsigned char *card_rom(unsigned int *size) { *size = 0; return NULL; }

/* Unit_GetDataProperty stand-in: a value the checks can recognise. */
uint32_t battle_unit_data(uint32_t unit, int property)
{
    if (property == 0x4f || property == 0x50)
        return 100 + (unit & 0xff);
    if (property == 0xb3 || property == 0xb4)
        return 7;
    return 0;
}

static void w32(uint32_t a, uint32_t v) { memcpy(window_host(a, 4), &v, 4); }

static char dir[512];
static int loaded;
/* The goldens run's dump of physical frame FRAME (ram-FRAME.bin). */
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

static void print(const char *name, const BattleSnapshot *s)
{
    if (!printing)
        return;
    printf("%s: sub %d actor %08x name %d len %d job %d lv %d hp %d/%d mp %d/%d face %d atl %d\n", name, s->sub,
           s->actor.address, s->actor.name_message, s->actor.name_length, s->actor.job_message, s->actor.level,
           s->actor.hp, s->actor.hp_max, s->actor.mp, s->actor.mp_max, s->actor.face, s->actor.atl);
    printf("  order %d, objective %d bytes, law %d broken %d privilege %d height %d\n", s->order_count,
           s->objective_length, s->law, s->law_broken, s->privilege, s->height_tenths);
    printf("  list type %d title %d help %d cancel %d config %d rows %d cursor %d first %d visible %d id %d\n",
           s->list_type, s->title_message, s->help_message, s->can_cancel, s->config_enabled, s->row_count,
           s->list.cursor, s->list.first_visible, s->list.visible_rows, s->list.id);
    for (int i = 0; i < s->row_count; i++)
        printf("  row %d item %d ability %d cost %d disabled %d\n", i, s->rows[i].item, s->rows[i].ability,
               s->rows[i].cost, s->rows[i].disabled);
    printf("  banner kind %d id %d rows %d; tile ability %d; target %d %08x; hit %d value %d back %d\n",
           s->banner.kind, s->banner.id, s->banner.row_count, s->tile_ability, s->target_valid, s->target.address,
           s->hit, s->value, s->can_back);
    printf("  windows %d, game layer %d (%08x), sequence %d law %d, gil %d, cursor %d,%d, results %d cards %d loot %d\n",
           s->window_count, s->game_layer, s->game_layer_handler, s->sequence, s->sequence_law, s->gil_shown,
           s->cursor_x, s->cursor_y, s->results.shown, s->results.card_count, s->results.loot_count);
    for (int i = 0; i < s->window_count; i++)
        printf("  window %d kind %d id %d rows %d face %d draw %d waits %d choosing %d\n", i, s->windows[i].kind,
               s->windows[i].id, s->windows[i].row_count, s->windows[i].face, s->windows[i].draw_enabled,
               s->windows[i].waits_a, s->windows[i].choosing);
}

/* The root command list of the tutorial's first turn (frame 19950):
 * Dakote, only Wait enabled (Move and Action dimmed on the DS screen). */
static void test_menu_root(void)
{
    if (!load(19950))
        return;
    BattleSnapshot s;
    CHECK(battle_read(&s) == 1);
    print("menu-root", &s);
    CHECK(s.sub == BATTLE_MENU && s.menu_live && s.player && s.actor_valid);
    CHECK(s.actor.address == 0x0212b358 && s.actor.name_message == 0x159 && s.actor.name_length == 0);
    CHECK(s.actor.job_message == 1035);   /* White Mage */
    CHECK(s.actor.level == 3 && s.actor.hp == 91 && s.actor.hp_max == 91 && s.actor.mp == 10 && s.actor.mp_max == 48);
    CHECK(!s.actor.enemy && s.actor.face == 100 + 0x58 && s.actor.atl == 6);
    CHECK(s.list_type == 0 && s.row_count == 3 && s.list.cursor == 2 && s.list.choosing);
    CHECK(s.rows[0].item == 2 && s.rows[1].item == 3 && s.rows[2].item == 4);
    CHECK(s.rows[0].disabled && s.rows[1].disabled && !s.rows[2].disabled);
    CHECK(s.help_message == 0x908b);      /* Wait's help */
    CHECK(s.can_cancel && s.config_enabled && s.title_message == 0);
    CHECK(s.height_tenths == 30);
    CHECK(s.law == 10 && !s.law_broken && s.privilege == -1);
    CHECK(s.objective_length == 18 && s.objective[0] == 0x05);
    CHECK(s.order_count == 8 && s.order[0].address == s.actor.address && s.order[1].address == 0x0212b23c);
    CHECK(s.banner.kind == -1);

    /* what lies over the battle: an open Obj window is drawn as a text
     * window, an unknown visible UiObj root keeps the game's UI layer, the
     * numeric window is the gil window */
    uint32_t list = *(uint32_t *)window_host(0x021299e8 + 4, 4);
    uint32_t head = *(uint32_t *)window_host(list, 4);
    uint32_t extra = 0x02300000;
    memset(window_host(extra, 0x908), 0, 0x908);
    w32(extra + 4, head);
    w32(extra + 8, 999);
    w32(extra + 0xc, 0);          /* a message window */
    w32(extra + 0x1a4, 3);
    w32(list, extra);
    CHECK(battle_read(&s) == 1 && s.sub == BATTLE_MENU && s.window_count == 1 && s.windows[0].id == 999);
    w32(extra + 0x1a4, 5);        /* closed: ignored */
    CHECK(battle_read(&s) == 1 && s.window_count == 0);
    w32(list, head);
    uint32_t root = 0x02300c00;
    memset(window_host(root, 0x80), 0, 0x80);
    w32(root, 0x02012345);
    w32(root + 0x78, 4);
    uint32_t slot = 0;
    for (int i = 0; i < 0x1c && !slot; i++)
        if (*(uint32_t *)window_host(0x02130fc8 + 4 * i, 4) == 0)
            slot = 0x02130fc8 + 4 * i;
    CHECK(slot != 0);
    if (slot) {
        w32(slot, root);
        CHECK(battle_read(&s) == 1 && s.sub == BATTLE_MENU && s.game_layer && s.game_layer_handler == 0x02012344);
        w32(root, 0x020e34a4);    /* the numeric window: drawn here as the gil window */
        CHECK(battle_read(&s) == 1 && !s.game_layer && s.gil_shown);
        w32(slot, 0);
        CHECK(battle_read(&s) == 1 && !s.game_layer && !s.gil_shown);
        /* the party menu as a scene task: the game's screen */
        w32(0x0212ee70, 1);
        CHECK(battle_read(&s) == 1 && s.game_layer && s.scene_task);
        w32(0x0212ee70, 0);
    }
    /* outside battle */
    w32(0x02129a74, 0);
    CHECK(battle_read(&s) == 0);
}

/* Aiming Fire (frame 22040): the cursor on the map, the ability-name
 * banner (an Obj framed window), Cancel shown. */
static void test_tile_ability(void)
{
    if (!load(22040))
        return;
    BattleSnapshot s;
    CHECK(battle_read(&s) == 1);
    print("tile-ability", &s);
    CHECK(s.sub == BATTLE_TILE && s.tile_ability == 0x3f);
    CHECK(s.actor.address == 0x0212b23c && s.actor.job_message == 1025);   /* Black Mage */
    CHECK(s.banner.kind == 1 && s.banner.id == 80 && s.banner.row_count == 1);
    CHECK(s.height_tenths == 30);
    /* without the Cancel panel this is not tile selection */
    uint32_t ctx = *(uint32_t *)window_host(0x02131658, 4);
    for (int i = 0; i < 6; i++) {
        uint32_t p = *(uint32_t *)window_host(ctx + 0x8c + 4 * i, 4);
        if (*(uint16_t *)window_host(p + 0x82, 2) == 0x23de)
            *(uint8_t *)window_host(p + 0x80, 1) = 3;
    }
    /* the map cursor still takes input without it: the free cursor */
    CHECK(battle_read(&s) == 1 && s.sub == BATTLE_FREE);
}

/* The tutorial between its lines (frame 20150): nothing open, nothing to
 * choose. */
static void test_idle(void)
{
    if (!load(20150))
        return;
    BattleSnapshot s;
    CHECK(battle_read(&s) == 1);
    print("idle", &s);
    CHECK(s.sub == BATTLE_WATCH && !s.actor_valid && !s.target_valid && !s.forecast_shown);
    CHECK(s.law == 10 && s.order_count == 8);
}

/* A tutorial line (frame 22850, an Obj message window over the battle). */
static void test_dialogue(void)
{
    if (!load(22850))
        return;
    BattleSnapshot s;
    CHECK(battle_read(&s) == 1);
    print("dialogue", &s);
    CHECK(s.sub == BATTLE_WATCH && !s.game_layer && s.window_count == 1 && s.windows[0].face && s.windows[0].waits_a);
}

/* The objective banner (frame 17900): the game's layer kept. */
static void test_objective_banner(void)
{
    if (!load(17900))
        return;
    BattleSnapshot s;
    CHECK(battle_read(&s) == 1);
    print("objective-banner", &s);
    /* drawn natively: the objective it shows (message 0xfffe) is the
     * record the sub display's message line shows once it is up (20150) */
    CHECK(s.sequence == BATTLE_SEQ_START_BANNER && s.sequence_shown && !s.game_layer);
    CHECK(s.banner_objective_length == 18 && s.objective_length == 0);
    unsigned char banner[BATTLE_TEXT_MAX];
    memcpy(banner, s.banner_objective, sizeof banner);
    if (load(20150)) {
        CHECK(battle_read(&s) == 1 && s.objective_length == 18 && !memcmp(s.objective, banner, 18));
        CHECK(s.sequence == BATTLE_SEQ_NONE && s.banner_objective_length == 0);
    }
}

/* The second battle's objective banner waiting for A (frame 58200: the
 * sequence at its command 6) and its timed battle start (62100), drawn
 * without the game's UI layer. */
static void test_banners_second_battle(void)
{
    BattleSnapshot s;
    if (load(58200)) {
        CHECK(battle_read(&s) == 1 && s.sequence == BATTLE_SEQ_START_BANNER && s.sequence_shown && s.sequence_waits);
        CHECK(!s.game_layer && s.banner_objective_length == 20);
    }
    if (load(62100)) {
        CHECK(battle_read(&s) == 1 && s.sequence == BATTLE_SEQ_TIMED_START && s.sequence_shown && !s.sequence_waits);
        CHECK(!s.game_layer);
    }
}

/* The party pick (frames 60200, 60336, 60450): the deployment strip
 * (display mode 1, sub display state 7) with six units, the hero placed;
 * the selected unit from the centre slot, or the requested unit while the
 * strip scrolls; the button panels sliding in; the Proceed prompt. */
static void test_deployment(void)
{
    BattleSnapshot s;
    if (load(60200)) {
        CHECK(battle_read(&s) == 1 && s.sub == BATTLE_DEPLOY && s.roster_count == 6 && !s.game_layer);
        CHECK(s.roster_placed[0] && !s.roster_placed[1] && !s.roster_placed[5] && s.roster_selected == 0 && s.roster_idle);
        CHECK(s.actor_valid && s.actor.address == 0x0212b120 && s.panel_count == 0 && s.pair_shown);
        /* the strip in another display mode, or the sub display elsewhere: not deployment */
        *(uint8_t *)window_host(0x02130be6, 1) = 0;
        CHECK(battle_read(&s) == 1 && s.sub != BATTLE_DEPLOY);
        load(60200);
        w32(0x02130188, 5);
        CHECK(battle_read(&s) == 1 && s.sub != BATTLE_DEPLOY);
    }
    if (load(60336)) {
        CHECK(battle_read(&s) == 1 && s.sub == BATTLE_DEPLOY && s.roster_selected == 1 && s.actor.address == 0x0212b23c);
        CHECK(!s.roster_idle); /* strip state 2: the requested unit is the selected one */
        CHECK(s.panel_count == 4 && s.panel_message[0] == 0x2339 && s.panel_message[1] == 0x233a);
        CHECK(s.panel_message[2] == 0x23dc && s.panel_message[3] == 0x23dd && !s.panel_live[0] && !s.panel_live[3]);
        /* the panels shown (state 2): live unless dimmed (+0x88 bit 18) */
        uint32_t ctx = *(uint32_t *)window_host(0x02131658, 4);
        for (int i = 0; i < 6; i++) {
            uint32_t p = *(uint32_t *)window_host(ctx + 0x8c + 4u * (uint32_t)i, 4);
            if (*(uint8_t *)window_host(p + 0x80, 1) == 1)
                *(uint8_t *)window_host(p + 0x80, 1) = 2;
        }
        uint32_t p3 = *(uint32_t *)window_host(ctx + 0x8c + 4u * 4, 4);
        w32(p3 + 0x88, 0x340000);
        CHECK(battle_read(&s) == 1 && s.panel_count == 4 && s.panel_live[0] && s.panel_live[2] && !s.panel_live[3]);
    }
    if (load(60450)) {
        CHECK(battle_read(&s) == 1 && s.sub == BATTLE_DEPLOY && s.window_count == 1 && s.windows[0].choosing);
        CHECK(s.panel_count == 4 && !s.panel_live[0]);
    }
}

/* After the spell (frame 22600): Hiero's facing pick (BattleContext
 * +0xc920 directionCursor set, CURSOR mode 0, the Cancel panel up). */
static void test_after_acting(void)
{
    if (!load(22600))
        return;
    BattleSnapshot s;
    CHECK(battle_read(&s) == 1);
    print("after-acting", &s);
    CHECK(s.sub == BATTLE_FACING && s.player && s.actor_valid && s.actor.address == 0x0212b23c);
}

/* Black Magick (frame 21905): rows are ability rows with
 * MP costs; help is the ability's (0x7918 + id). */
static void test_menu_abilities(void)
{
    if (!load(21905))
        return;
    BattleSnapshot s;
    CHECK(battle_read(&s) == 1 && s.sub == BATTLE_MENU && s.menu_live);
    CHECK(s.list_type == 2 && s.title_message == 2004 && s.row_count == 3);
    CHECK(s.rows[0].ability == 0x3f && s.rows[0].cost == 8 && !s.rows[0].disabled);
    CHECK(s.rows[1].cost == 8 && s.rows[1].disabled && s.rows[2].disabled);
    CHECK(s.help_message == 0x7918 + 0x3f);
}

/* The Action list (frame 21870): Attack and the job's group. */
static void test_menu_action(void)
{
    if (!load(21870))
        return;
    BattleSnapshot s;
    CHECK(battle_read(&s) == 1 && s.sub == BATTLE_MENU && s.list_type == 1 && s.title_message == 0x2336);
    CHECK(s.row_count == 2 && s.rows[0].item == 5 && s.rows[1].item == 6 && s.list.cursor == 1);
    CHECK(s.help_message == 0x7530 + 4);
}

/* The root list sliding out after Move (frame 19745): drawn, no input. */
static void test_menu_closing(void)
{
    if (!load(19745))
        return;
    BattleSnapshot s;
    CHECK(battle_read(&s) == 1 && s.sub == BATTLE_MENU && !s.menu_live && s.row_count == 3);
}

/* The hero's turn (frame 25660): his name is the entered one. */
static void test_menu_hero(void)
{
    if (!load(25660))
        return;
    BattleSnapshot s;
    CHECK(battle_read(&s) == 1 && s.sub == BATTLE_MENU);
    CHECK(s.actor.name_message == 1 && s.actor.name_length == 4 && s.actor.name[0] == 0x0d);
}

/* Fire on Klesta (frame 22110): 99%, 27, Back allowed. */
static void test_confirm(void)
{
    if (!load(22110))
        return;
    BattleSnapshot s;
    CHECK(battle_read(&s) == 1 && s.sub == BATTLE_CONFIRM && s.player);
    CHECK(s.hit == 99 && s.value == 27 && s.can_back && s.forecast_shown);
    CHECK(s.target_valid && s.target.address == 0x02129fb4 && s.target.enemy && s.target.name_message == 679);
    CHECK(s.banner.kind == 1 && s.banner.row_count == 1);
}

/* Moving (frame 19780). */
static void test_tile_move(void)
{
    if (!load(19780))
        return;
    BattleSnapshot s;
    CHECK(battle_read(&s) == 1 && s.sub == BATTLE_TILE && s.tile_ability == 0 && s.banner.kind == -1);
}

/* Cid (a guest, so the AI) aiming at Klesta (frame 24150): watched, with
 * the forecast and no buttons. */
static void test_watch_ai(void)
{
    if (!load(24150))
        return;
    BattleSnapshot s;
    CHECK(battle_read(&s) == 1 && s.sub == BATTLE_WATCH && !s.player);
    CHECK(s.forecast_shown && s.hit == 99 && s.target_valid && s.target.address == 0x02129fb4);
}

/* The law card (frame 18260): the law sequence with its description, an
 * Obj framed window under a message request; drawn natively, not the
 * game's layer. */
static void test_law_card(void)
{
    if (!load(18260))
        return;
    BattleSnapshot s;
    CHECK(battle_read(&s) == 1 && s.sequence == BATTLE_SEQ_LAW && s.sequence_law == 10);
    CHECK(!s.game_layer && s.window_count == 1 && s.windows[0].kind == TEXTWIN_FRAMED && s.windows[0].row_count == 2);
}

/* The clear banner (frame 37520): its art is the game's (keep_ui). */
static void test_clear_banner(void)
{
    if (!load(37520))
        return;
    BattleSnapshot s;
    CHECK(battle_read(&s) == 1 && s.sequence == BATTLE_SEQ_CLEAR && s.clear_variant == 0);
    /* drawn natively (the battle_clear art): no game layer */
    CHECK(s.sequence_shown && !s.game_layer);
}

/* The EXP cards (frame 37700): Luso, Hiero, Dakote, EXP 60 with bonus 2, 2,
 * 1, no level up (the DS screen's cards). */
static void test_exp_cards(void)
{
    if (!load(37700))
        return;
    BattleSnapshot s;
    CHECK(battle_read(&s) == 1 && s.sub == BATTLE_RESULTS && !s.game_layer && s.results.card_count == 3);
    CHECK(s.results.cards[0].unit.address == 0x0212b120 && s.results.cards[0].unit.level == 1);
    CHECK(s.results.cards[1].unit.address == 0x0212b23c && s.results.cards[2].unit.address == 0x0212b358);
    CHECK(s.results.cards[0].gain == 60 && s.results.cards[0].bonus == 2 && s.results.cards[2].bonus == 1);
    CHECK(s.results.cards[0].bonus_shown && !s.results.cards[0].levels && !s.results.cards[0].mvp);
}

/* The loot list (frame 37850): one item, its row out. */
static void test_loot(void)
{
    if (!load(37850))
        return;
    BattleSnapshot s;
    CHECK(battle_read(&s) == 1 && s.sub == BATTLE_RESULTS && !s.game_layer);
    CHECK(s.results.loot_count == 1 && s.results.loot[0] == 180 && s.results.loot_rows == 1 && s.results.card_count == 0);
}

/* The second battle. The privilege pick (frame 60700): title, list and
 * description Obj windows, drawn natively. */
static void test_privilege(void)
{
    if (!load(60700))
        return;
    BattleSnapshot s;
    CHECK(battle_read(&s) == 1 && s.sequence == BATTLE_SEQ_PRIVILEGE && !s.game_layer && s.window_count == 3);
    CHECK(s.windows[1].kind == TEXTWIN_LIST && s.windows[1].choosing && s.windows[1].row_count == 5);
}

/* The script's number pair (frame 59700): 1 / 5. */
static void test_number_pair(void)
{
    if (!load(59700))
        return;
    BattleSnapshot s;
    CHECK(battle_read(&s) == 1 && !s.game_layer && s.pair_shown && s.pair_first == 1 && s.pair_second == 5);
}

/* The judge's notice after a law is broken (frame 64500): a framed window
 * waiting for A, in the results sub-state's scene mode. */
static void test_judge_notice(void)
{
    if (!load(64500))
        return;
    BattleSnapshot s;
    CHECK(battle_read(&s) == 1 && !s.game_layer && s.window_count == 1 && s.windows[0].waits_a);
}

/* The results readers on edits of a battle dump (frame 19950): a growth
 * flow with an EXP panel of two cards, then a loot list
 * (docs/native/views/remaining.md section 3). */
static void test_results_synthetic(void)
{
    if (!load(19950))
        return;
    uint32_t flow = 0x02300000, panel = 0x02300100, card0 = 0x02300200, card1 = 0x02300300, loot = 0x02300400;
    memset(window_host(flow, 0x600), 0, 0x600);
    w32(0x02131ce8, flow);
    *(uint8_t *)window_host(flow + 0x7c, 1) = 2;
    w32(flow + 0x88, panel);
    *(uint8_t *)window_host(panel + 0x7c, 1) = 4;
    *(uint8_t *)window_host(panel + 0x86, 1) = 2;
    w32(panel + 0x94, card0);
    w32(panel + 0x98, card1);
    /* card 0: Dakote (level 3, EXP read from the dump), +40 EXP, bonus 75,
     * levelled up; card 1: Hiero, +12, bonus hidden, MVP */
    uint32_t dakote = 0x0212b358, hiero = 0x0212b23c;
    uint8_t exp = *(uint8_t *)window_host(dakote + 0x1b, 1);
    *(uint8_t *)window_host(card0 + 0x7c, 1) = 4;
    w32(card0 + 0x80, dakote);
    *(uint8_t *)window_host(card0 + 0x87, 1) = 40;
    /* progress 40 + bonus = EXP + 175: two levels, 25 EXP left */
    *(uint16_t *)window_host(card0 + 0x88, 2) = (uint16_t)(135 + exp);
    w32(card0 + 0x98, 4);
    *(uint8_t *)window_host(card1 + 0x7c, 1) = 4;
    w32(card1 + 0x80, hiero);
    *(uint8_t *)window_host(card1 + 0x87, 1) = 12;
    w32(card1 + 0x98, 3);
    BattleSnapshot s;
    CHECK(battle_read(&s) == 1 && s.sub == BATTLE_RESULTS && s.results.shown && s.results.live);
    CHECK(s.results.card_count == 2 && s.results.loot_count == 0 && !s.game_layer);
    CHECK(s.results.cards[0].unit.address == dakote && s.results.cards[0].gain == 40 && s.results.cards[0].bonus_shown);
    CHECK(s.results.cards[0].levels == 2 && !s.results.cards[0].mvp);
    CHECK(s.results.cards[1].gain == 12 && !s.results.cards[1].bonus_shown && s.results.cards[1].mvp && !s.results.cards[1].levels);
    /* a card still settling: not live */
    *(uint8_t *)window_host(card1 + 0x7c, 1) = 3;
    CHECK(battle_read(&s) == 1 && s.results.shown && !s.results.live);
    /* the loot list: two items, one row out so far */
    *(uint8_t *)window_host(flow + 0x7c, 1) = 4;
    w32(flow + 0x8c, loot);
    *(uint8_t *)window_host(loot + 0x7c, 1) = 3;
    *(uint8_t *)window_host(loot + 0x84, 1) = 1;
    *(uint8_t *)window_host(loot + 0x85, 1) = 2;
    *(uint16_t *)window_host(loot + 0x86, 2) = 0x1b0;
    *(uint16_t *)window_host(loot + 0x88, 2) = 0x1c2;
    CHECK(battle_read(&s) == 1 && s.sub == BATTLE_RESULTS && s.results.loot_count == 2 && s.results.loot_rows == 1);
    CHECK(s.results.loot[0] == 0x1b0 && s.results.loot[1] == 0x1c2 && !s.results.live);
    *(uint8_t *)window_host(loot + 0x7c, 1) = 4;
    *(uint8_t *)window_host(loot + 0x84, 1) = 2;
    CHECK(battle_read(&s) == 1 && s.results.loot_rows == 2 && s.results.live);
    /* after the battle context is gone the results are still claimed */
    w32(0x02129a74, 0);
    CHECK(battle_read(&s) == 1 && s.sub == BATTLE_RESULTS && s.order_count == 0);
    w32(0x02131ce8, 0);
    CHECK(battle_read(&s) == 0);
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "usage: read_battle_test DUMP_DIR [--print]\n");
        return 2;
    }
    snprintf(dir, sizeof dir, "%s", argv[1]);
    printing = argc > 2 && !strcmp(argv[2], "--print");
    /* --frame N...: print what the reader makes of those dumps */
    if (argc > 2 && !strcmp(argv[2], "--frame")) {
        printing = 1;
        for (int i = 3; i < argc; i++)
            if (load(atoi(argv[i]))) {
                BattleSnapshot s;
                printf("frame %s: read %d\n", argv[i], battle_read(&s));
                print(argv[i], &s);
                for (int k = 0; k < s.results.card_count; k++)
                    printf("  card %d unit %08x lv %d exp %d gain %d bonus %d shown %d mvp %d levels %d\n", k,
                           s.results.cards[k].unit.address, s.results.cards[k].unit.level,
                           *(uint8_t *)window_host(s.results.cards[k].unit.address + 0x1b, 1), s.results.cards[k].gain,
                           s.results.cards[k].bonus, s.results.cards[k].bonus_shown, s.results.cards[k].mvp,
                           s.results.cards[k].levels);
                for (int k = 0; k < s.results.loot_count; k++)
                    printf("  loot %d item %d\n", k, s.results.loot[k]);
                printf("  live %d rows %d pair %d %d/%d\n", s.results.live, s.results.loot_rows, s.pair_shown,
                       s.pair_first, s.pair_second);
                for (int r = 0; r < 0x1c; r++) {
                    uint32_t o = *(uint32_t *)window_host(0x02130fc8 + 4 * r, 4);
                    if (o >= 0x02000000 && o < 0x02400000 && (*(uint32_t *)window_host(o + 0x78, 4) & 4))
                        printf("  root %08x\n", *(uint32_t *)window_host(o, 4) & ~1u);
                }
            }
        return 0;
    }
    test_menu_root();
    test_tile_ability();
    test_idle();
    test_dialogue();
    test_objective_banner();
    test_after_acting();
    test_menu_abilities();
    test_menu_action();
    test_menu_closing();
    test_menu_hero();
    test_confirm();
    test_tile_move();
    test_watch_ai();
    test_results_synthetic();
    test_law_card();
    test_clear_banner();
    test_exp_cards();
    test_loot();
    test_privilege();
    test_number_pair();
    test_judge_notice();
    test_banners_second_battle();
    test_deployment();
    if (!loaded)
        fprintf(stderr, "read_battle_test: SKIPPED: no dumps in %s (run sh tools/native/onescreen_goldens.sh)\n", dir);
    printf("read_battle_test: %d dumps, %d checks, %d failures\n", loaded, checks, failures);
    return failures != 0;
}
