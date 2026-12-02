/* port/ui/read_bazaar.c against main RAM dumps of the bazaar fixture (the
 * bazaar row of tools/native/onescreen/fixtures.tsv: the --screens ds
 * run's ram-FRAME.bin, 4 MiB of main RAM then I/O), and against edits of
 * them that must make the reader decline. The reader calls no game
 * function. Dumps are game data: they stay under build/.
 *   read_bazaar_test DUMP_DIR [--print] */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ram.h"
#include "read_bazaar.h"

static int failures, checks, printing;
#define CHECK(cond) do { checks++; if (!(cond)) { fprintf(stderr, "%s:%d: CHECK failed: %s\n", __FILE__, __LINE__, #cond); failures++; } } while (0)

enum { BASE = 0x02000000, SIZE = 0x400000, SHOP = 0x02139b40, REGISTRY = 0x02130fc8 };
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

static void print(int frame, const BazaarSnapshot *s)
{
    if (!printing)
        return;
    printf("%d: sub %d groups %d selected %d leave %d slots %d slot %d labels %d %d %d chosen %x %x %x masks %x %x %x"
           " matched %x grade %d result %d\n", frame, s->sub, s->count, s->selected, s->may_leave, s->slot_count, s->slot,
           s->slot_label[0], s->slot_label[1], s->slot_label[2], s->chosen[0], s->chosen[1], s->chosen[2],
           s->slot_mask[0], s->slot_mask[1], s->slot_mask[2], s->matched_item, s->matched_grade, s->result_message);
    for (int i = 0; i < s->count && i < 4; i++)
        printf("  group %d dim %d grades %d %d %d %d %d\n", s->groups[i].group, s->groups[i].dimmed, s->groups[i].grade[0],
               s->groups[i].grade[1], s->groups[i].grade[2], s->groups[i].grade[3], s->groups[i].grade[4]);
    printf("  picker off %d categories %d (%d %d) at %d, loot %d selected %d", s->input_off, s->category_count,
           s->category_code[0], s->category_code[1], s->category, s->loot_count, s->loot_selected);
    for (int i = 0; i < s->loot_count && i < 4; i++)
        printf(" [%x owned %d rank %d dim %d chosen %d]", s->loot[i].item, s->loot[i].owned, s->loot[i].rank_marks,
               s->loot[i].dimmed, s->loot[i].chosen);
    printf("\n  receipt %x page %d\n", s->receipt_item, s->receipt_page);
}

/* The group list as the bazaar opens: Bronze Armor's only recipe (grade 1,
 * whose mark the game draws under the letter E) has all its loot (mark 3),
 * the other grades have none (1). */
static void test_list(void)
{
    if (!load(4560))
        return;
    BazaarSnapshot s;
    CHECK(bazaar_read(&s) == 1);
    print(4560, &s);
    CHECK(s.sub == BAZAAR_LIST && s.count == 11 && s.selected == 0 && !s.may_leave);
    CHECK(s.groups[0].group == 1 && s.groups[1].group == 2 && s.groups[10].group == 72 && !s.groups[0].dimmed);
    CHECK(s.groups[0].grade[0] == 3 && s.groups[0].grade[1] == 1 && s.groups[0].grade[4] == 1);
    CHECK(s.groups[2].grade[0] == 2 && s.groups[2].grade[4] == 1);
    CHECK(s.slot_count == 2 && s.slot_label[0] == 18057 && s.slot_label[1] == 18060 && s.chosen[0] == 0);
    CHECK(s.matched_item == 0 && s.matched_grade == 0);
    /* declines: no bazaar block; a root the bazaar does not show; a state past 1 */
    uint32_t r = r32(SHOP);
    w32(SHOP, 0);
    CHECK(bazaar_read(&s) == 0);
    w32(SHOP, r);
    uint32_t root = r32(REGISTRY + 4), handler = r32(root);
    w32(root, 0x02107e68); /* the shop's item list */
    CHECK(bazaar_read(&s) == 0);
    w32(root, handler);
    w32(r, 2);
    CHECK(bazaar_read(&s) == 0);
    w32(r, 0);
    CHECK(bazaar_read(&s) == 1);
}

static void test_pick(void)
{
    BazaarSnapshot s;
    if (load(4900)) {
        CHECK(bazaar_read(&s) == 1);
        print(4900, &s);
        CHECK(s.sub == BAZAAR_PICK && !s.input_off && s.category_count == 2 && s.category == 0);
        CHECK(s.category_code[0] == 2 && s.category_code[1] == 5);
        CHECK(s.loot_count == 1 && s.loot_selected == 0 && s.loot[0].item == 0x1dd && s.loot[0].owned == 5);
        CHECK(s.loot[0].chosen && !s.loot[0].dimmed && s.loot[0].rank_marks == 0);
        CHECK(s.slot == 0 && s.chosen[0] == 0x1dd && s.slot_mask[0] == 1 && s.result_message == 24001);
    }
    if (load(5100)) {
        CHECK(bazaar_read(&s) == 1);
        print(5100, &s);
        CHECK(s.sub == BAZAAR_PICK && s.category == 1 && s.loot_count == 1 && s.loot[0].item == 0x22e);
        CHECK(!s.loot[0].chosen && s.chosen[0] == 0x1dd && s.chosen[1] == 0);
    }
    /* the trade prompt: the picker's keys are off, the recipe matched
     * Bronze Armor (none owned yet: ????) */
    if (load(5200)) {
        CHECK(bazaar_read(&s) == 1);
        print(5200, &s);
        CHECK(s.sub == BAZAAR_PICK && s.input_off && s.chosen[1] == 0x22e && s.slot == 1);
        CHECK(s.matched_item == 0x145 && s.matched_grade == 1 && s.result_message == 18018);
    }
}

static void test_receipt(void)
{
    BazaarSnapshot s;
    if (load(5520)) {
        CHECK(bazaar_read(&s) == 1);
        print(5520, &s);
        CHECK(s.sub == BAZAAR_RECEIPT && s.receipt_item == 0x145 && s.receipt_page == 0);
    }
    if (load(5650)) {
        CHECK(bazaar_read(&s) == 1);
        print(5650, &s);
        CHECK(s.sub == BAZAAR_RECEIPT && s.receipt_page == 1);
    }
    /* back on the list: Bronze Armor is dimmed (traded last), its grade-1
     * recipe now listed (state 3 turns the untouched mark to 0) */
    if (load(6300)) {
        CHECK(bazaar_read(&s) == 1);
        print(6300, &s);
        CHECK(s.sub == BAZAAR_LIST && s.groups[0].dimmed && s.may_leave);
        CHECK(s.groups[0].grade[0] == 0 && s.groups[0].grade[4] == 1);
    }
}

int main(int argc, char **argv)
{
    if (argc < 2) {
        fprintf(stderr, "usage: read_bazaar_test DUMP_DIR [--print]\n");
        return 2;
    }
    snprintf(dir, sizeof dir, "%s", argv[1]);
    printing = argc > 2 && !strcmp(argv[2], "--print");
    test_list();
    test_pick();
    test_receipt();
    if (!loaded)
        fprintf(stderr, "read_bazaar_test: SKIPPED: no dumps in %s (run sh tools/native/onescreen_goldens.sh)\n", dir);
    printf("read_bazaar_test: %d dumps, %d checks, %d failures\n", loaded, checks, failures);
    return failures != 0;
}
