/* Device glyph selection (port/ui/glyphs.c): which art each DS button gets
 * for the keyboard and each gamepad layout. */
#include <stdio.h>
#include <string.h>

#include "glyphs.h"

static int failures;
#define CHECK(c) do { if (!(c)) { printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); failures++; } } while (0)

static int is_cell(UiGlyphArt a, UiGlyph cell) { return a.kind == UI_GLYPH_ART_COM_KEY && a.cell == cell; }
static int is_cap(UiGlyphArt a, const char *label) { return a.kind == UI_GLYPH_ART_KEYCAP && a.label && !strcmp(a.label, label); }
static int is_shape(UiGlyphArt a, UiGlyphShape s) { return a.kind == UI_GLYPH_ART_SHAPE && a.shape == s; }

int main(void)
{
    /* keyboard: the keys display_sdl.c key_bit maps; arrows keep the game's D-pad art */
    static const char *const keys[] = {"X", "Z", "S", "A", "Q", "W"};
    for (UiGlyph g = UI_GLYPH_A; g <= UI_GLYPH_R; g++)
        for (UiPadLayout pad = 0; pad < UI_PAD_COUNT; pad++)
            CHECK(is_cap(ui_glyph_art(UI_DEVICE_KEYBOARD, pad, g), keys[g]));
    for (UiGlyph g = UI_GLYPH_DPAD_LEFT; g <= UI_GLYPH_DPAD_RIGHT; g++) {
        CHECK(is_cell(ui_glyph_art(UI_DEVICE_KEYBOARD, UI_PAD_DS, g), g));
        for (UiPadLayout pad = 0; pad < UI_PAD_COUNT; pad++)
            CHECK(is_cell(ui_glyph_art(UI_DEVICE_GAMEPAD, pad, g), g));
    }
    CHECK(is_cap(ui_glyph_art(UI_DEVICE_KEYBOARD, UI_PAD_XBOX, UI_GLYPH_START), "Return"));
    CHECK(is_cap(ui_glyph_art(UI_DEVICE_KEYBOARD, UI_PAD_XBOX, UI_GLYPH_SELECT), "Delete"));

    /* DS-positional and Nintendo pads: the game's own art, letter for letter */
    for (UiGlyph g = UI_GLYPH_A; g <= UI_GLYPH_R; g++) {
        CHECK(is_cell(ui_glyph_art(UI_DEVICE_GAMEPAD, UI_PAD_DS, g), g));
        CHECK(is_cell(ui_glyph_art(UI_DEVICE_GAMEPAD, UI_PAD_NINTENDO, g), g));
    }
    CHECK(is_cap(ui_glyph_art(UI_DEVICE_GAMEPAD, UI_PAD_NINTENDO, UI_GLYPH_START), "+"));
    CHECK(is_cap(ui_glyph_art(UI_DEVICE_GAMEPAD, UI_PAD_NINTENDO, UI_GLYPH_SELECT), "-"));
    CHECK(is_cap(ui_glyph_art(UI_DEVICE_GAMEPAD, UI_PAD_DS, UI_GLYPH_START), "Start"));

    /* Xbox: DS A is the east button, printed B; B south (A); X north (Y); Y west (X) */
    CHECK(is_cell(ui_glyph_art(UI_DEVICE_GAMEPAD, UI_PAD_XBOX, UI_GLYPH_A), UI_GLYPH_B));
    CHECK(is_cell(ui_glyph_art(UI_DEVICE_GAMEPAD, UI_PAD_XBOX, UI_GLYPH_B), UI_GLYPH_A));
    CHECK(is_cell(ui_glyph_art(UI_DEVICE_GAMEPAD, UI_PAD_XBOX, UI_GLYPH_X), UI_GLYPH_Y));
    CHECK(is_cell(ui_glyph_art(UI_DEVICE_GAMEPAD, UI_PAD_XBOX, UI_GLYPH_Y), UI_GLYPH_X));
    CHECK(is_cell(ui_glyph_art(UI_DEVICE_GAMEPAD, UI_PAD_XBOX, UI_GLYPH_L), UI_GLYPH_L));
    CHECK(is_cap(ui_glyph_art(UI_DEVICE_GAMEPAD, UI_PAD_XBOX, UI_GLYPH_START), "Menu"));
    CHECK(is_cap(ui_glyph_art(UI_DEVICE_GAMEPAD, UI_PAD_XBOX, UI_GLYPH_SELECT), "View"));

    /* PlayStation: east circle, south cross, north triangle, west square */
    CHECK(is_shape(ui_glyph_art(UI_DEVICE_GAMEPAD, UI_PAD_PLAYSTATION, UI_GLYPH_A), UI_SHAPE_CIRCLE));
    CHECK(is_shape(ui_glyph_art(UI_DEVICE_GAMEPAD, UI_PAD_PLAYSTATION, UI_GLYPH_B), UI_SHAPE_CROSS));
    CHECK(is_shape(ui_glyph_art(UI_DEVICE_GAMEPAD, UI_PAD_PLAYSTATION, UI_GLYPH_X), UI_SHAPE_TRIANGLE));
    CHECK(is_shape(ui_glyph_art(UI_DEVICE_GAMEPAD, UI_PAD_PLAYSTATION, UI_GLYPH_Y), UI_SHAPE_SQUARE));
    CHECK(is_cell(ui_glyph_art(UI_DEVICE_GAMEPAD, UI_PAD_PLAYSTATION, UI_GLYPH_R), UI_GLYPH_R));
    CHECK(is_cap(ui_glyph_art(UI_DEVICE_GAMEPAD, UI_PAD_PLAYSTATION, UI_GLYPH_START), "Options"));

    /* out of range: a visible placeholder, never an out-of-bounds cell */
    CHECK(is_cap(ui_glyph_art(UI_DEVICE_GAMEPAD, UI_PAD_DS, UI_GLYPH_COUNT), "?"));
    CHECK(is_cell(ui_glyph_art(UI_DEVICE_GAMEPAD, UI_PAD_COUNT, UI_GLYPH_A), UI_GLYPH_A));

    UiDevice d = UI_DEVICE_KEYBOARD;
    UiPadLayout p = UI_PAD_DS;
    CHECK(ui_glyph_parse_device("playstation", &d, &p) == 0 && d == UI_DEVICE_GAMEPAD && p == UI_PAD_PLAYSTATION);
    CHECK(ui_glyph_parse_device("keyboard", &d, &p) == 0 && d == UI_DEVICE_KEYBOARD);
    CHECK(ui_glyph_parse_device("gamecube", &d, &p) != 0 && d == UI_DEVICE_KEYBOARD);

    if (failures)
        return 1;
    printf("glyph_test: ok\n");
    return 0;
}
