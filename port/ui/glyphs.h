/* Which button glyph the one-screen UI draws for a DS button: the device
 * last used (keyboard keys as port/host/display_sdl.c maps them, or the
 * gamepad's face buttons by the layout SDL reports). Pure selection, no
 * drawing (widgets.c draws). docs/native/views/settings.md "Glyphs". */
#ifndef PORT_UI_GLYPHS_H
#define PORT_UI_GLYPHS_H

/* DS buttons. Values up to UI_GLYPH_DPAD_RIGHT are fixed (views store them). */
typedef enum {
    UI_GLYPH_A, UI_GLYPH_B, UI_GLYPH_X, UI_GLYPH_Y, UI_GLYPH_L, UI_GLYPH_R,
    UI_GLYPH_DPAD_LEFT, UI_GLYPH_DPAD_DOWN, UI_GLYPH_DPAD_UP, UI_GLYPH_DPAD_RIGHT,
    UI_GLYPH_START, UI_GLYPH_SELECT, UI_GLYPH_COUNT,
} UiGlyph;

typedef enum { UI_DEVICE_KEYBOARD, UI_DEVICE_GAMEPAD } UiDevice;

/* A gamepad's face-button labelling. The DS's A/B/X/Y sit east/south/
 * north/west (display_sdl.c gamepad_keys), which is where a Nintendo pad
 * has the same letters; an Xbox pad has B/A/Y/X there, a PlayStation pad
 * circle/cross/triangle/square. UI_PAD_DS: a pad SDL gives no labels for
 * (the DS's letters by position). */
typedef enum { UI_PAD_DS, UI_PAD_NINTENDO, UI_PAD_XBOX, UI_PAD_PLAYSTATION, UI_PAD_COUNT } UiPadLayout;

typedef enum {
    UI_GLYPH_ART_COM_KEY, /* a 16x16 cell of the game's com_key texture (CELL: a UiGlyph A..DPAD_RIGHT) */
    UI_GLYPH_ART_KEYCAP,  /* a keycap or pill with LABEL, built at run time */
    UI_GLYPH_ART_SHAPE,   /* a round face button with SHAPE, built at run time */
} UiGlyphArtKind;

typedef enum { UI_SHAPE_NONE, UI_SHAPE_CROSS, UI_SHAPE_CIRCLE, UI_SHAPE_SQUARE, UI_SHAPE_TRIANGLE } UiGlyphShape;

typedef struct {
    UiGlyphArtKind kind;
    UiGlyph cell;
    const char *label;
    UiGlyphShape shape;
} UiGlyphArt;

UiGlyphArt ui_glyph_art(UiDevice device, UiPadLayout pad, UiGlyph glyph);
/* "keyboard", "ds", "nintendo", "xbox", "playstation": 0 and the device and
 * layout, else -1 (FFTA2_UI_DEVICE, for headless captures). */
int ui_glyph_parse_device(const char *name, UiDevice *device, UiPadLayout *pad);

#endif
