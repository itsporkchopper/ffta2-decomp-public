#include "glyphs.h"

#include <string.h>

/* The keyboard key each DS button is on (display_sdl.c key_bit). The
 * D-pad is the arrow keys: the game's own D-pad art stands for them, as
 * views use it as scroll and tab arrows. */
static const char *const keyboard_keys[UI_GLYPH_COUNT] = {
    [UI_GLYPH_A] = "X", [UI_GLYPH_B] = "Z", [UI_GLYPH_X] = "S", [UI_GLYPH_Y] = "A",
    [UI_GLYPH_L] = "Q", [UI_GLYPH_R] = "W",
    [UI_GLYPH_START] = "Return", [UI_GLYPH_SELECT] = "Delete", /* SDLK_RETURN, SDLK_BACKSPACE */
};

/* Start and Select by layout (SDL_GAMEPAD_BUTTON_START / _BACK). */
static const char *const start_labels[UI_PAD_COUNT] = {
    [UI_PAD_DS] = "Start", [UI_PAD_NINTENDO] = "+", [UI_PAD_XBOX] = "Menu", [UI_PAD_PLAYSTATION] = "Options",
};
static const char *const select_labels[UI_PAD_COUNT] = {
    [UI_PAD_DS] = "Select", [UI_PAD_NINTENDO] = "-", [UI_PAD_XBOX] = "View", [UI_PAD_PLAYSTATION] = "Create",
};

UiGlyphArt ui_glyph_art(UiDevice device, UiPadLayout pad, UiGlyph glyph)
{
    UiGlyphArt art = {UI_GLYPH_ART_COM_KEY, glyph, NULL, UI_SHAPE_NONE};
    if (glyph < 0 || glyph >= UI_GLYPH_COUNT)
        return (UiGlyphArt){UI_GLYPH_ART_KEYCAP, UI_GLYPH_A, "?", UI_SHAPE_NONE};
    if (pad < 0 || pad >= UI_PAD_COUNT)
        pad = UI_PAD_DS;
    if (device == UI_DEVICE_KEYBOARD) {
        if (keyboard_keys[glyph])
            art = (UiGlyphArt){UI_GLYPH_ART_KEYCAP, glyph, keyboard_keys[glyph], UI_SHAPE_NONE};
        return art;
    }
    if (glyph == UI_GLYPH_START || glyph == UI_GLYPH_SELECT)
        return (UiGlyphArt){UI_GLYPH_ART_KEYCAP, glyph,
                            glyph == UI_GLYPH_START ? start_labels[pad] : select_labels[pad], UI_SHAPE_NONE};
    if (pad == UI_PAD_XBOX) {
        /* the game's own lettered buttons, by the letter the pad prints there */
        static const UiGlyph xbox[] = {
            [UI_GLYPH_A] = UI_GLYPH_B, [UI_GLYPH_B] = UI_GLYPH_A, [UI_GLYPH_X] = UI_GLYPH_Y, [UI_GLYPH_Y] = UI_GLYPH_X,
        };
        if (glyph <= UI_GLYPH_Y)
            art.cell = xbox[glyph];
    } else if (pad == UI_PAD_PLAYSTATION && glyph <= UI_GLYPH_Y) {
        static const UiGlyphShape shapes[] = {
            [UI_GLYPH_A] = UI_SHAPE_CIRCLE, [UI_GLYPH_B] = UI_SHAPE_CROSS,
            [UI_GLYPH_X] = UI_SHAPE_TRIANGLE, [UI_GLYPH_Y] = UI_SHAPE_SQUARE,
        };
        art = (UiGlyphArt){UI_GLYPH_ART_SHAPE, glyph, NULL, shapes[glyph]};
    }
    return art;
}

int ui_glyph_parse_device(const char *name, UiDevice *device, UiPadLayout *pad)
{
    static const struct { const char *name; UiDevice device; UiPadLayout pad; } names[] = {
        {"keyboard", UI_DEVICE_KEYBOARD, UI_PAD_DS}, {"ds", UI_DEVICE_GAMEPAD, UI_PAD_DS},
        {"nintendo", UI_DEVICE_GAMEPAD, UI_PAD_NINTENDO}, {"xbox", UI_DEVICE_GAMEPAD, UI_PAD_XBOX},
        {"playstation", UI_DEVICE_GAMEPAD, UI_PAD_PLAYSTATION},
    };
    for (unsigned int i = 0; name && i < sizeof names / sizeof names[0]; i++)
        if (!strcmp(name, names[i].name)) {
            *device = names[i].device;
            *pad = names[i].pad;
            return 0;
        }
    return -1;
}
