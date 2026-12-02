/* Themes (kit_theme.h): the records, the constructors, and one panel per
 * theme drawn to build/native/kit/themes.png. */
#include <stdio.h>
#include <string.h>

#include "kit.h"
#include "kit_theme.h"

static int checks, failures;

#define CHECK(cond, ...) \
    do { \
        checks++; \
        if (!(cond)) { \
            failures++; \
            printf("FAIL %s:%d: ", __FILE__, __LINE__); \
            printf(__VA_ARGS__); \
            printf("\n"); \
        } \
    } while (0)

static Canvas a, b;

/* One panel in the current theme with its origin at X, Y. */
static void panel(Canvas *c, int x, int y, const KitTheme *t, unsigned int tick)
{
    UiRect r = {x, y, 120, 300};
    kit_theme_backdrop(c, r, r, t);
    UiRect content = kit_theme_window(c, r, (UiRect){x + 4, y + 4, 112, 110}, t ? t->name : "current", t);
    KitTextStyle body = kit_theme_text(t, KIT_ROLE_BODY, KIT_LEFT), value = kit_theme_text(t, KIT_ROLE_VALUE, KIT_RIGHT);
    KitTextStyle muted = kit_theme_text(t, KIT_ROLE_MUTED, KIT_LEFT), selected = kit_theme_text(t, KIT_ROLE_SELECTED, KIT_LEFT);
    kit_text_markup(c, r, (UiRect){content.x, content.y, content.w, 16}, "Body text", &body);
    kit_text_markup(c, r, (UiRect){content.x, content.y, content.w, 16}, "128", &value);
    kit_text_markup(c, r, (UiRect){content.x, content.y + 16, content.w, 16}, "Selected", &selected);
    kit_text_markup(c, r, (UiRect){content.x, content.y + 32, content.w, 16}, "Muted", &muted);
    kit_theme_gauge(c, r, (UiRect){content.x, content.y + 52, content.w, 6}, 64, 100, t);
    static const KitRow rows[] = {{"Attack", "12", 0, -1}, {"Guard", "4", 0, -1}, {"Flee", NULL, 1, -1}, {"Items", "9", 0, -1}};
    KitList list = kit_theme_list(t);
    list.selected = 1;
    kit_list_window(c, r, (UiRect){x + 4, y + 120, 112, 84}, rows, 4, &list);
    KitBox box = kit_theme_box(t);
    box.tick = tick;
    kit_text_box_markup(c, r, (UiRect){x + 4, y + 210, 112, 60}, "Press {A}", &box);
    static const KitHint hints[] = {{UI_GLYPH_A, "OK"}};
    KitHints h = kit_theme_hints(t);
    kit_hint_bar(c, r, (UiRect){x, y + 280, 120, 20}, hints, 1, &h, NULL);
}

int main(int argc, char **argv)
{
    /* the records */
    for (int i = 0; i < KIT_THEME_COUNT; i++) {
        const KitTheme *t = kit_theme(i);
        CHECK(t && t->name && kit_theme_named(t->name) == t, "theme %d has a name that finds it", i);
        CHECK(t->alpha >= 0 && t->alpha <= 31 && t->dim >= 0 && t->dim <= 31 && t->palette >= -1, "theme %s ranges", t->name);
        for (int r = 0; r < KIT_ROLE_COUNT; r++)
            CHECK(t->ink[r] >= 0 && t->ink[r] < 20 && t->ink[r] != 6 && t->ink[r] != 7, "theme %s role %d ink %d", t->name, r, t->ink[r]);
        for (int k = 0; k < i; k++)
            CHECK(memcmp(&kit_theme(k)->window, &t->window, sizeof *t - sizeof t->name) != 0, "themes %d and %d differ", k, i);
    }
    CHECK(kit_theme(-1) == kit_theme(KIT_THEME_GAME) && kit_theme(999) == kit_theme(KIT_THEME_GAME), "out of range is the game theme");
    CHECK(kit_theme_named("nope") == NULL && kit_theme_named(NULL) == NULL, "unknown names");
    /* the game theme is the kit's defaults */
    KitFrame f = kit_theme_frame(kit_theme(KIT_THEME_GAME)), d = kit_frame_default();
    CHECK(memcmp(&f, &d, sizeof f) == 0, "the game theme's frame is the default frame");
    /* current theme */
    CHECK(kit_theme_current() == kit_theme(KIT_THEME_GAME), "current starts as game");
    kit_theme_set(kit_theme(KIT_THEME_DUSK));
    CHECK(kit_theme_current() == kit_theme(KIT_THEME_DUSK), "set");
    f = kit_theme_frame(NULL);
    CHECK(f.color == kit_theme(KIT_THEME_DUSK)->color, "NULL means the current theme");
    KitTheme mine = *kit_theme(KIT_THEME_GLASS);
    mine.alpha = 9, mine.ink[KIT_ROLE_TITLE] = 1, mine.shadow_color = 0xff102030u;
    kit_theme_set(&mine);
    f = kit_theme_frame(NULL);
    KitTextStyle s = kit_theme_text(NULL, KIT_ROLE_TITLE, KIT_CENTER);
    CHECK(f.alpha == 9 && s.ink == 1 && s.align == KIT_CENTER && s.shadow == 1 && s.shadow_color == 0xff102030u, "a copied theme is used");
    s = kit_theme_text(NULL, (KitRole)99, KIT_LEFT);
    CHECK(s.ink == mine.ink[KIT_ROLE_BODY], "a bad role is body");
    kit_theme_set(NULL);
    CHECK(kit_theme_current() == kit_theme(KIT_THEME_GAME), "reset");
    KitList l = kit_theme_list(kit_theme(KIT_THEME_PAPER));
    KitBox box = kit_theme_box(kit_theme(KIT_THEME_PAPER));
    KitHints h = kit_theme_hints(kit_theme(KIT_THEME_PAPER));
    CHECK(l.style == KIT_FRAME_LIST_MIRROR && l.selected == -1 && l.scrollbar == 1 && box.style == KIT_FRAME_FULL && box.open == -1 &&
              box.reveal == -1 && h.band == kit_theme(KIT_THEME_PAPER)->band && l.frame.color == kit_theme(KIT_THEME_PAPER)->color,
          "constructors carry the theme");
    /* nothing draws, and nothing crashes, without a ROM (fills aside) */
    canvas_clear(&a, 0);
    kit_theme_window(&a, KIT_ALL, (UiRect){0, 0, 100, 80}, "x", NULL);
    kit_theme_backdrop(NULL, KIT_ALL, KIT_ALL, NULL);
    kit_theme_gauge(NULL, KIT_ALL, KIT_ALL, 1, 2, NULL);

    if (argc < 3 || kit_open(argv[1]) != 0) {
        printf("skipped the drawing part: no ROM\n");
        printf("kit_theme_test: %d checks, %d failures\n", checks, failures);
        return failures ? 1 : 0;
    }
    /* each theme draws, differently from the others, inside its panel, the same anywhere on the 16:9 canvas */
    static Canvas sheet, each[KIT_THEME_COUNT];
    canvas_clear(&sheet, 0);
    for (int i = 0; i < KIT_THEME_COUNT; i++) {
        panel(&sheet, 8 + 126 * i, 30, kit_theme(i), 0);
        canvas_clear(&each[i], 0);
        panel(&each[i], 10, 20, kit_theme(i), 0);
        int painted = 0, outside = 0;
        for (int y = 0; y < UI_H; y++)
            for (int x = 0; x < UI_W; x++) {
                int in = x >= 10 && x < 130 && y >= 20 && y < 320;
                painted += in && each[i].px[y][x] != 0;
                outside += !in && each[i].px[y][x] != 0;
            }
        CHECK(painted == 120 * 300 && outside == 0, "theme %d fills its panel only (%d, %d outside)", i, painted, outside);
        for (int k = 0; k < i; k++)
            CHECK(memcmp(&each[k], &each[i], sizeof each[i]) != 0, "themes %d and %d look different", k, i);
        canvas_clear(&b, 0);
        panel(&b, 510, 50, kit_theme(i), 0);
        int same = 1;
        for (int y = 0; y < 300 && same; y++)
            same = memcmp(&b.px[50 + y][510], &each[i].px[20 + y][10], 120 * sizeof b.px[0][0]) == 0;
        CHECK(same, "theme %d is the same at the far side of the canvas", i);
        /* the current theme through NULL equals the theme passed */
        kit_theme_set(kit_theme(i));
        canvas_clear(&a, 0);
        KitTheme named = *kit_theme(i);
        panel(&a, 10, 20, NULL, 0);
        canvas_clear(&b, 0);
        panel(&b, 10, 20, &named, 0);
        /* the heading differs ("current" against the name): compare below it */
        same = 1;
        for (int y = 60; y < 320 && same; y++)
            same = memcmp(&a.px[y][10], &b.px[y][10], 120 * sizeof a.px[0][0]) == 0;
        CHECK(same, "theme %d as the current theme", i);
        kit_theme_set(NULL);
    }
    char path[512];
    snprintf(path, sizeof path, "%s/themes.png", argv[2]);
    CHECK(kit_canvas_write_png(&sheet, KIT_ALL, path) == 0, "write %s", path);
    printf("kit_theme_test: %d checks, %d failures\n", checks, failures);
    return failures ? 1 : 0;
}
