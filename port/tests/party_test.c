/* port/ui/read_party.c and port/ui/view_party.c against whole-RAM dumps
 * (--ram-dump: 4 MiB main RAM, then I/O) of the stock party fixtures
 * (port/tests/party_test.sh makes them). The game getters the reader calls
 * are stubbed: Unit_CalculateDerivedProperty answers 1000 + kind (so the
 * stat routing is checked, not the game's sums), ItemData_GetRecord reads
 * the item table the dump holds, Unit_GetDataProperty answers 0 (no faces).
 *   party_test DUMP_DIR [ROM [PNG_DIR]]
 * With ROM, each dump's view is built too (and written to PNG_DIR). */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "canvas.h"
#include "read_party.h"
#include "ram.h"
#include "scene.h"
#include "view.h"
#include "widgets.h"

static int failures;
#define CHECK(cond) do { if (!(cond)) { fprintf(stderr, "%s: %s:%d: CHECK failed: %s\n", current, __FILE__, __LINE__, #cond); failures++; } } while (0)
static const char *current = "";

enum { BASE = 0x02000000, SIZE = 0x400000 };
static uint8_t ram[SIZE];

static const uint8_t *at(uint32_t a, unsigned n)
{
    if (a < BASE || a - BASE > SIZE - n) {
        fprintf(stderr, "%s: unguarded read at 0x%08x\n", current, a);
        abort();
    }
    return ram + (a - BASE);
}
uint32_t ui_read32(uint32_t a) { const uint8_t *p = at(a, 4); return p[0] | p[1] << 8 | p[2] << 16 | (uint32_t)p[3] << 24; }
uint16_t ui_read16(uint32_t a) { const uint8_t *p = at(a, 2); return (uint16_t)(p[0] | p[1] << 8); }
uint8_t ui_read8(uint32_t a) { return *at(a, 1); }
int ui_in_main_ram(uint32_t a, unsigned int offset) { return a >= BASE && a <= BASE + SIZE - 4 - offset; }
int ui_top_engine(void) { return 0; }

const uint32_t ui_common_roots[] = {0x020deb14, 0x020def9c, 0x020e34a4, 0x020e40bc};
const int ui_common_root_count = 4;
int ui_roots_only(const uint32_t *allowed, int count, uint32_t required)
{
    int found = !required;
    for (int i = 0; i < 0x1c; i++) {
        uint32_t object = ui_read32(0x02130fc8 + 4 * i);
        if (!ui_in_main_ram(object, 0x7c) || !(ui_read32(object + 0x78) & 4))
            continue;
        uint32_t handler = ui_read32(object) & ~1u;
        if (handler == required)
            found = 1;
        int known = 0;
        for (int k = 0; k < count && !known; k++)
            known = handler == allowed[k];
        for (int k = 0; k < ui_common_root_count && !known; k++)
            known = handler == ui_common_roots[k];
        if (!known)
            return 0;
    }
    return found;
}

uint32_t Unit_CalculateDerivedProperty(uint32_t unit, uint32_t equipment_override, int32_t kind)
{
    (void)unit;
    (void)equipment_override;
    return 1000 + (uint32_t)kind;
}
uint32_t Unit_GetDataProperty(uint32_t unit, uint32_t property) { (void)unit; (void)property; return 0; }
/* ItemData_GetRecord.c over SystemData_GetTable(16) (SystemDataTableLoads.c:85-91:
 * gSystemDataTables 0x02131458, pending requests 0x0213145c, 8-byte records) */
uint32_t ItemData_GetRecord(int item)
{
    if (ui_read32(0x0213145c + 8 * 16))
        return 0;
    uint32_t table = ui_read32(0x02131458 + 8 * 16);
    if (!table)
        return 0;
    if (item < 0) item = 0;
    if (item > 411) item = 411;
    return table + 40u * (uint32_t)item;
}

/* JobLabel_GetUnitTypes.c over SystemData_GetTable(36) (58 x 4 bytes). The
 * other permission-page getters are stubbed: every job known and none
 * permitted (the permission values are the goldens' to check). */
uint32_t JobLabel_GetUnitTypes(int label)
{
    if (ui_read32(0x0213145c + 8 * 36))
        return 0;
    uint32_t table = ui_read32(0x02131458 + 8 * 36);
    if (!table)
        return 0;
    if (label < 0) label = 0;
    if (label > 57) label = 57;
    return table + 4u * (uint32_t)label;
}
unsigned int UnitData_GetProperty(uint32_t template_index, uint32_t unit_type, int property) { return 0; }
uint32_t SystemData_GetUnitTypeRequirementRecord(int index) { return 0; }
int SaveData_GetFlag(unsigned int flag) { return 0; }
uint32_t UnitRoster_FindByProperty(unsigned int property, unsigned int value) { return 0; }

static unsigned char *rom_data;
static unsigned int rom_size;
const unsigned char *card_rom(unsigned int *size)
{
    *size = rom_size;
    return rom_data;
}
unsigned long long ui_frame(void) { return 0; }

static const char *dir;
static int load(const char *name)
{
    char path[1024];
    snprintf(path, sizeof path, "%s/%s.bin", dir, name);
    FILE *f = fopen(path, "rb");
    current = name;
    if (!f || fread(ram, 1, SIZE, f) != SIZE) {
        fprintf(stderr, "party: missing dump %s\n", path);
        if (f) fclose(f);
        failures++;
        return 0;
    }
    fclose(f);
    return 1;
}

static PartySnapshot s;

static void test_roster(void)
{
    if (!load("eq-4000"))
        return;
    CHECK(party_read(&s) == 1);
    CHECK(s.sub == PARTY_ROSTER);
    CHECK(s.mode == 0 && s.task_state == 53 && s.cursor_on_unit);
    CHECK(s.count == 6 && s.selected == 0);
    const PartyUnit *u = &s.units[0];
    /* Luso: the name entry text (SaveMetadata +0x2c), not a message */
    CHECK(u->name_message == -1 && u->name_length == 4 && memcmp(u->name, "\x0d\x30\x2e\x2a", 4) == 0);
    CHECK(u->number == 1 && u->job == 1 && u->level == 1 && u->exp == 62);
    CHECK(u->hp == 90 && u->hp_max == 90 && u->mp == 0 && u->mp_max == 14);
    CHECK(u->label_message == 0x3e9 && u->help_message == 0x9471);
    CHECK(u->equipment[0] == 0x19 && u->equipment[1] == 0x121 && u->equipment[2] == 0x139 &&
          u->equipment[3] == 0x144 && u->equipment[4] == 0);
    CHECK(u->sets[0] == 1 && u->sets[1] == 86 && u->r_ability == 0 && u->p_ability == 0);
    /* Unit_CalculateEquipmentStats' kinds, in its out[] order */
    CHECK(s.stats_valid);
    CHECK(s.stats[STAT_ATTACK] == 1000 + 0x21 && s.stats[STAT_DEFENSE] == 1000 + 0x22 &&
          s.stats[STAT_MAGICK] == 1000 + 0x23 && s.stats[STAT_RESISTANCE] == 1000 + 0x24 &&
          s.stats[STAT_MOVE] == 1000 + 0x5d && s.stats[STAT_JUMP] == 1000 + 0x5e &&
          s.stats[STAT_EVASION] == 1000 + 0x75 && s.stats[STAT_SPEED] == 1000 + 0x11);
    CHECK(s.comparison == 0 && s.detail_view == 1);
    CHECK(s.menu_window == -1 && s.list_message == 0);
    CHECK(s.units[1].name_message == 0x65 && s.units[5].level == 3);
    CHECK(s.gil > 0);

    if (!load("eq-4600"))
        return;
    CHECK(party_read(&s) == 1);
    CHECK(s.sub == PARTY_ROSTER && s.selected == 1);
    CHECK(s.units[1].job == 25 && s.units[1].hp == 83 && s.units[1].mp_max == 41);
}

static void test_commands(void)
{
    if (!load("eq-5200"))
        return;
    CHECK(party_read(&s) == 1);
    CHECK(s.sub == PARTY_COMMANDS && s.task_state == 11);
    CHECK(s.menu_window == 0x14 && s.help_window == 0x13);
}

static void test_slots(void)
{
    if (!load("eq-5800"))
        return;
    CHECK(party_read(&s) == 1);
    CHECK(s.sub == PARTY_SLOTS_VIEW && s.view == 3);
    CHECK(s.list_count == 6 && s.list_selected == 0);
    CHECK(s.slots[0].item == 0x80 && s.slots[1].item == 0x167 && s.slots[2].item == 0);
    CHECK(s.slot_last_message == 9173);
    /* the sheet shows the Rod's own bonuses: Attack 18, Magick 2 (DS shot) */
    CHECK(s.comparison == 2 && s.sheet_item == 0x80);
    CHECK(s.item_bonus[STAT_ATTACK] == 18 && s.item_bonus[STAT_MAGICK] == 2 && s.item_bonus[STAT_DEFENSE] == 0);
}

static void test_candidates(void)
{
    /* Hiero's sheet on the DS: Attack 34, Defense 35, Magick 27,
     * Resistance 58, Move 3, Jump 2, Evasion 0, Speed 56 */
    static const int current_stats[STAT_COUNT] = {34, 35, 27, 58, 3, 2, 0, 56};
    if (!load("eq-6500"))
        return;
    CHECK(party_read(&s) == 1);
    CHECK(s.sub == PARTY_CANDIDATES && s.view == 14);
    CHECK(s.list_count == 2 && s.list_selected == 0 && s.equip_slot == 0);
    CHECK(s.candidates[0].item == 0x80 && s.candidates[1].item == 0x8e);
    CHECK(s.candidates[0].allowed);
    /* the White Staff's only copy is equipped by someone else: dimmed (no spare copy) */
    CHECK(s.candidates[1].equipped == 1 && s.candidates[1].owned == 1 && !s.candidates[1].allowed);
    CHECK(s.bank_present[s.bank]);
    /* the Rod is what Hiero holds: the preview totals are the current stats */
    CHECK(s.comparison == 1);
    for (int i = 0; i < STAT_COUNT; i++)
        CHECK(s.compare[i] == current_stats[i]);

    if (!load("eq-7100"))
        return;
    CHECK(party_read(&s) == 1);
    CHECK(s.sub == PARTY_CANDIDATES && s.list_selected == 1);
    /* White Staff: Attack +1, Magick -2, Resistance +5 (DS shot) */
    CHECK(s.compare[STAT_ATTACK] == 35 && s.compare[STAT_MAGICK] == 25 && s.compare[STAT_RESISTANCE] == 63 &&
          s.compare[STAT_DEFENSE] == 35 && s.compare[STAT_SPEED] == 56);
}

static void test_jobs(void)
{
    if (!load("jobs-6000"))
        return;
    CHECK(party_read(&s) == 1);
    CHECK(s.sub == PARTY_JOBS && s.view == 6);
    CHECK(s.list_count >= 5 && s.list_selected == 1);
    CHECK(s.jobs[1].current && s.jobs[1].type == 25 && !s.jobs[1].hidden);
    CHECK(s.jobs[2].hidden && !s.jobs[2].selectable);
    CHECK(s.comparison == 3);
    if (!load("jobs-6500"))
        return;
    CHECK(party_read(&s) == 1);
    CHECK(s.sub == PARTY_JOBS && s.list_selected == 2);
}

static void test_abilities(void)
{
    /* the Set Abilities tutorial over the unit menu (message 0xcb7f, TS 26) */
    if (!load("ab-6500"))
        return;
    CHECK(party_read(&s) == 1);
    CHECK(s.sub == PARTY_NOTICE && s.task_state == 26);
    CHECK(s.menu_window == 0x14 && s.message_window >= 0 && s.list_message);
    /* CTX +0xcc still names the unit menu after it closes (view 14) */
    if (load("eq-6500")) {
        CHECK(party_read(&s) == 1);
        CHECK(s.menu_window == -1);
    }
    /* Set Abilities (view 5): Black Magick, the empty secondary set, R, P */
    if (!load("ab-7400"))
        return;
    CHECK(party_read(&s) == 1);
    CHECK(s.sub == PARTY_ABILITY_SLOTS && s.view == 5 && s.detail_view == 4);
    CHECK(s.list_count == 4 && s.list_selected == 1);
    CHECK(s.categories[0].category == 0x60 && s.categories[0].id == 4 && s.categories[0].fixed);
    CHECK(s.categories[1].category == 0x61 && s.categories[1].id == 0);
    CHECK(s.categories[2].category == 0x63 && s.categories[3].category == 0x64);
    if (!load("ab-7900"))
        return;
    CHECK(party_read(&s) == 1);
    CHECK(s.sub == PARTY_ABILITY_SLOTS && s.list_selected == 2);
}

static void test_variants(void)
{
    /* roster, D-pad Down: the map cursor leaves Luso for an empty tile */
    if (load("rdown-4200")) {
        CHECK(party_read(&s) == 1);
        CHECK(s.sub == PARTY_ROSTER && s.selected == 0 && !s.cursor_on_unit);
    }
    /* A on the White Staff: the list's validation message (+0x21c bit 15) */
    if (load("dimmed-7400")) {
        CHECK(party_read(&s) == 1);
        CHECK(s.sub == PARTY_CANDIDATES && s.list_message && s.message_window >= 0);
    }
    /* Dismiss Unit: the confirmation (TS 24) after the unit menu closed */
    if (load("dismiss-6100")) {
        CHECK(party_read(&s) == 1);
        CHECK(s.sub == PARTY_NOTICE && s.task_state == 24 && s.menu_window == -1 && s.message_window >= 0);
    }
    /* Y in the job list: the help window over the list */
    if (load("jhelp-6300")) {
        CHECK(party_read(&s) == 1);
        CHECK(s.sub == PARTY_JOBS && s.help_window >= 0 && !s.list_message);
    }
}

static void test_item_info(void)
{
    /* L on a candidate (White Staff, item 142): Item Info's permission page
     * over the candidates, the sheet's unit cleared */
    if (load("perm-7300")) {
        CHECK(party_read(&s) == 1);
        CHECK(s.sub == PARTY_CANDIDATES && s.permissions && s.info_item == 142);
        CHECK(s.nequippers == 56 && s.equippers[0].available && !s.equippers[0].permission);
    }
    /* then R: the preview (view 13) with the page still up; its one row is
     * Cure (55), 10 x 10 AP, White Mage's label, the unit's progress shown */
    if (load("perm-8000")) {
        CHECK(party_read(&s) == 1);
        CHECK(s.sub == PARTY_PREVIEW && s.view == 13 && s.permissions && s.info_item == 142);
        CHECK(s.abilities.count == 1 && s.abilities.selected == 0);
        CHECK(s.abilities.rows[0].ability == 55 && s.abilities.rows[0].ap == 100);
        CHECK(s.abilities.rows[0].shows_job && s.abilities.rows[0].job_type != 0);
        CHECK(s.abilities.rows[0].shows_progress && s.abilities.rows[0].percent == 0 && !s.abilities.rows[0].learned);
    }
}

extern const View view_party;
static Canvas canvas;

static void render(const char *name, const char *png_dir)
{
    if (!load(name))
        return;
    SceneState scene = {0};
    scene.scene = 3;
    scene.sub = UI_SUB_PARTY;
    scene.family = UI_FAMILY_PARTY;
    int matched = view_party.match(&scene);
    CHECK(matched);
    if (!matched)
        return;
    ViewFrame frame = {0};
    canvas_clear(&canvas, 0);
    view_party.build(&scene, &canvas, &frame);
    CHECK(frame.backdrop_3d == 1);
    if (png_dir) {
        char path[1024];
        snprintf(path, sizeof path, "%s/%s.png", png_dir, name);
        canvas_write_png(&canvas, path);
    }
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "usage: party_test DUMP_DIR [ROM [PNG_DIR]]\n");
        return 2;
    }
    dir = argv[1];
    test_roster();
    test_commands();
    test_slots();
    test_candidates();
    test_jobs();
    test_abilities();
    test_variants();
    test_item_info();
    if (argc > 2) {
        FILE *f = fopen(argv[2], "rb");
        if (f) {
            fseek(f, 0, SEEK_END);
            rom_size = (unsigned int)ftell(f);
            fseek(f, 0, SEEK_SET);
            rom_data = malloc(rom_size);
            if (!rom_data || fread(rom_data, 1, rom_size, f) != rom_size)
                rom_size = 0;
            fclose(f);
        }
        if (rom_size && ui_kit_init() == 0) {
            static const char *const names[] = {"eq-4000", "eq-4600", "eq-5200", "eq-5800", "eq-6500", "eq-7100",
                                                "jobs-6000", "jobs-6500", "ab-6500", "ab-7400", "ab-7900", "rdown-4200", "dimmed-7400", "dismiss-6100", "jhelp-6300", "perm-7300", "perm-8000"};
            for (unsigned i = 0; i < sizeof names / sizeof *names; i++)
                render(names[i], argc > 3 ? argv[3] : NULL);
        } else {
            printf("party: view checks skipped (no ROM)\n");
        }
        free(rom_data);
    }
    if (failures) {
        printf("party: %d failures\n", failures);
        return 1;
    }
    printf("party: ok\n");
    return 0;
}
