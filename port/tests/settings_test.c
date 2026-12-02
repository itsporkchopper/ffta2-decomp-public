/* The settings screen (port/ui/settings.c): grouping, keyboard/gamepad
 * navigation, toggling through the store (and its failure), and, with the
 * ROM, pointer hits on the drawn screen, every label's encoding and width,
 * and preview images in build/native/onescreen/ (settings-*.png, and the
 * glyph sets in glyphs.png).
 *   settings_test [ROM OUT_DIR] */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "font.h"
#include "settings.h"
#include "strings.h"
#include "text.h"
#include "widgets.h"

#define GAMEPLAY_OPTION(id, flag, label, group, fallback, install) void install(void) {}
#include "gameplay_options.def"
#undef GAMEPLAY_OPTION

static unsigned char *rom_bytes;
static unsigned int rom_size;
const unsigned char *card_rom(unsigned int *size)
{
    *size = rom_size;
    return rom_bytes;
}

static int failures;
#define CHECK(c) do { if (!(c)) { printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); failures++; } } while (0)

static int saves, fail_saves, last_id = -1, last_enabled = -1;
static int fake_save(void *context, unsigned id, int enabled)
{
    (void)context;
    saves++;
    last_id = (int)id;
    last_enabled = enabled;
    return fail_saves ? -1 : 0;
}

static void keys(unsigned int k) { settings_input(&(UiEvent){UI_KEYS, 0, 0, k}); }
static void click(float x, float y) { settings_input(&(UiEvent){UI_POINTER_DOWN, x, y, 0}); settings_input(&(UiEvent){UI_POINTER_UP, x, y, 0}); }
enum { K_A = 1, K_B = 2, K_RIGHT = 16, K_LEFT = 32, K_UP = 64, K_DOWN = 128, K_R = 256, K_L = 512 };

/* Every character has a glyph of its own (the encoder's fallback is '?'). */
static int encodes(const char *s)
{
    unsigned char q, b;
    text_encode_ascii("?", &q, 1);
    for (; *s; s++) {
        char one[2] = {*s, 0};
        if (text_encode_ascii(one, &b, 1) != 1 || (b == q && *s != '?'))
            return 0;
    }
    return 1;
}

static int width(const char *s)
{
    unsigned char b[256];
    int n = text_encode_ascii(s, b, sizeof b);
    return n > 0 ? font_measure(b, n) : 1 << 20;
}

static Canvas canvas;

int main(int argc, char **argv)
{
    /* every option once, by group, in the .def's order */
    int total = 0, seen[GAMEPLAY_OPTION_COUNT] = {0};
    for (int g = 0; g < GAMEPLAY_GROUP_COUNT; g++) {
        int last = -1;
        for (int row = 0; row < settings_rows(g); row++) {
            int id = settings_option(g, row);
            CHECK(id > last && (int)gameplay_options[id].group == g);
            if (id >= 0)
                seen[id]++;
            last = id;
            total++;
        }
        CHECK(settings_option(g, settings_rows(g)) == -1);
    }
    CHECK(total == GAMEPLAY_OPTION_COUNT);
    for (unsigned id = 0; id < GAMEPLAY_OPTION_COUNT; id++) {
        CHECK(seen[id] == 1);
        CHECK(settings_description(id)[0] != 0);
    }

    /* saved state as the panel shows it; CLI switches do not change it */
    unsigned fast = GAMEPLAY_fast_text, ap = GAMEPLAY_double_ap;
    SettingsStore store = {
        .saved = {gameplay_option_bit(fast), gameplay_option_bit(fast)},
        .cli = {gameplay_option_bit(ap), gameplay_option_bit(ap)},
        .save = fake_save,
    };
    settings_open(&store);
    CHECK(settings_is_open() && !settings_should_close());
    CHECK(settings_saved_on(fast) && !settings_saved_on(ap));
    CHECK(settings_group() == GAMEPLAY_GROUP_presentation && settings_row() == 0);

    /* Up/Down within a group (wrapping), Left/Right and L/R between groups */
    int n0 = settings_rows(0);
    for (int i = 0; i < n0; i++)
        keys(K_DOWN);
    CHECK(settings_row() == 0);
    keys(K_UP);
    CHECK(settings_row() == n0 - 1);
    keys(K_RIGHT);
    CHECK(settings_group() == 1 && settings_row() == 0);
    keys(K_R);
    CHECK(settings_group() == 2);
    keys(K_L);
    keys(K_LEFT);
    CHECK(settings_group() == 0);
    keys(K_LEFT);
    CHECK(settings_group() == GAMEPLAY_GROUP_COUNT - 1);

    /* A toggles through the store; a failed save keeps the saved state */
    keys(K_RIGHT); /* presentation */
    int row = 0;
    while (settings_option(0, row) != (int)fast)
        keys(K_DOWN), row++;
    keys(K_A);
    CHECK(saves == 1 && last_id == (int)fast && last_enabled == 0);
    CHECK(!settings_saved_on(fast) && settings_status() == SETTINGS_STATUS_SAVED);
    fail_saves = 1;
    keys(K_A);
    CHECK(saves == 2 && last_enabled == 1);
    CHECK(!settings_saved_on(fast) && settings_status() == SETTINGS_STATUS_FAILED);
    fail_saves = 0;
    keys(K_A);
    CHECK(settings_saved_on(fast) && settings_status() == SETTINGS_STATUS_SAVED);
    keys(K_B);
    CHECK(settings_should_close());
    settings_close();
    CHECK(!settings_is_open() && !settings_should_close());
    CHECK(settings_input(&(UiEvent){UI_KEYS, 0, 0, K_A}) == 0 && saves == 3);

    if (argc > 2) {
        FILE *f = fopen(argv[1], "rb");
        if (f && !fseek(f, 0, SEEK_END)) {
            long size = ftell(f);
            rom_bytes = malloc((size_t)size);
            rewind(f);
            rom_size = rom_bytes && fread(rom_bytes, 1, (size_t)size, f) == (size_t)size ? (unsigned int)size : 0;
        }
        if (f)
            fclose(f);
        CHECK(ui_kit_init() == 0);
    }
    if (ui_kit_ready()) {
        const char *out = argv[2];
        char path[512];
        /* words: each has the font's glyphs, labels fit their row, each
         * description fits its two lines */
        for (unsigned id = 0; id < GAMEPLAY_OPTION_COUNT; id++) {
            CHECK(encodes(gameplay_options[id].label) && width(gameplay_options[id].label) <= 472 - 16 - 150 - 4);
            CHECK(encodes(settings_description(id)) && width(settings_description(id)) <= 2 * (624 - 24) - 120);
            if (!encodes(settings_description(id)) || !encodes(gameplay_options[id].label))
                printf("  option %s\n", gameplay_options[id].flag);
        }
        for (int s = S_GAMEPLAY_OPTIONS; s <= S_SETTINGS_FAILED; s++)
            CHECK(encodes(ui_string(s)));
        for (UiPadLayout pad = 0; pad < UI_PAD_COUNT; pad++)
            for (UiGlyph g = UI_GLYPH_START; g <= UI_GLYPH_SELECT; g++) {
                UiGlyphArt art = ui_glyph_art(UI_DEVICE_GAMEPAD, pad, g);
                CHECK(encodes(art.label));
            }
        CHECK(encodes("Return") && encodes("Delete"));

        /* pointer: a group, a row (focus and toggle), hover, the hints */
        store.saved = (GameplayOverrides){0};
        settings_open(&store);
        settings_build(&canvas, NULL);
        snprintf(path, sizeof path, "%s/settings-presentation.png", out);
        CHECK(canvas_write_png(&canvas, path) == 0);
        click(24, 24 + 8 + 2 * 20 + 8); /* Party */
        CHECK(settings_group() == GAMEPLAY_GROUP_party);
        settings_build(&canvas, NULL);
        int id = settings_option(GAMEPLAY_GROUP_party, 1);
        saves = 0;
        click(300, 24 + 26 + 1 * 18 + 8);
        CHECK(settings_row() == 1 && saves == 1 && last_id == id && settings_saved_on((unsigned)id));
        settings_input(&(UiEvent){UI_POINTER_MOVE, 300, 24 + 26 + 3 * 18 + 8, 0});
        CHECK(settings_row() == 3 && saves == 1);
        settings_build(&canvas, NULL);
        snprintf(path, sizeof path, "%s/settings-party.png", out);
        CHECK(canvas_write_png(&canvas, path) == 0);
        click(630, UI_H - 8); /* Back: rightmost hint */
        CHECK(settings_should_close());
        settings_close();

        /* the CLI marker and a failed save, over a dimmed backdrop, on a pad */
        static Canvas under;
        canvas_clear(&under, UI_RGBA(40, 90, 160, 255));
        ui_set_device(UI_DEVICE_GAMEPAD);
        ui_set_pad_layout(UI_PAD_PLAYSTATION);
        settings_open(&store);
        keys(K_R);
        keys(K_R); /* party: double AP is its first row */
        fail_saves = 1;
        keys(K_A);
        fail_saves = 0;
        settings_build(&canvas, &under);
        CHECK(settings_status() == SETTINGS_STATUS_FAILED);
        snprintf(path, sizeof path, "%s/settings-failed.png", out);
        CHECK(canvas_write_png(&canvas, path) == 0);
        settings_close();

        /* one-letter keycaps stay 16 wide: hint bars keep their pixels */
        ui_set_device(UI_DEVICE_KEYBOARD);
        for (UiGlyph g = UI_GLYPH_A; g <= UI_GLYPH_DPAD_RIGHT; g++)
            CHECK(ui_glyph_width(g) == 16);
        /* the glyph sets: keyboard, then each pad layout, every button */
        canvas_clear(&canvas, UI_RGBA(12, 10, 14, 255));
        for (int set = 0; set <= UI_PAD_COUNT; set++) {
            ui_set_device(set == 0 ? UI_DEVICE_KEYBOARD : UI_DEVICE_GAMEPAD);
            ui_set_pad_layout(set == 0 ? UI_PAD_DS : (UiPadLayout)(set - 1));
            int x = 8;
            for (UiGlyph g = 0; g < UI_GLYPH_COUNT; g++) {
                ui_glyph(&canvas, x, 8 + set * 24, g);
                CHECK(ui_glyph_width(g) >= 16);
                x += ui_glyph_width(g) + 4;
            }
        }
        snprintf(path, sizeof path, "%s/glyphs.png", out);
        CHECK(canvas_write_png(&canvas, path) == 0);
    } else
        printf("settings_test: no ROM, drawing skipped\n");

    if (failures)
        return 1;
    printf("settings_test: ok\n");
    return 0;
}
