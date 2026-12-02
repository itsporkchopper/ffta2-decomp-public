/* The one-screen widget kit: panels, text, button glyphs, the status strip
 * and the hint bar, all from the game's own art and font
 * (docs/superpowers/specs/2026-12-01-onescreen-ui-design.md section 2). */
#ifndef PORT_UI_WIDGETS_H
#define PORT_UI_WIDGETS_H

#include "canvas.h"
#include "glyphs.h"

/* Font palette blocks (font.h) by role. */
enum { UI_INK = 17, UI_INK_SOFT = 0, UI_INK_HEADER = 15, UI_INK_DIM = 4, UI_INK_HOT = 9, UI_INK_ACCENT = 14 };

/* Panel tints: the game draws its windows white-framed and tints them per
 * window (Obj_DrawWindowFrame.c:91-92). */
enum { UI_PANEL_SHOP, UI_PANEL_INFO, UI_PANEL_DARK, UI_PANEL_MODAL, UI_PANEL_COUNT };

/* Open the ROM through card_rom and load the font. 0 on success. */
int ui_kit_init(void);
int ui_kit_ready(void);

void ui_panel(Canvas *c, UiRect r, int tint);
/* A highlight bar (selected row). */
void ui_bar(Canvas *c, UiRect r, unsigned int rgba);
/* The same for a list's selection: the bar slides to R's row over a few
 * frames when the selection moves (motion.h; KEY names the list), and
 * jumps there with reduced motion. */
void ui_select_bar(Canvas *c, int key, UiRect r, unsigned int rgba);

enum { UI_LEFT, UI_CENTER, UI_RIGHT };
/* Encoded game text in R (one line, clipped), vertically centred. */
int ui_text(Canvas *c, UiRect r, const unsigned char *encoded, int length, int align, int ink);
/* A game message by id (group * 1000 + index, text.md). */
int ui_message(Canvas *c, UiRect r, int message, int align, int ink);
/* Port-only words and numbers (encoded with text_encode_ascii). */
int ui_ascii(Canvas *c, UiRect r, const char *ascii, int align, int ink);
int ui_number(Canvas *c, UiRect r, long value, int align, int ink);
int ui_message_width(int message);

/* Button glyphs (glyphs.h) for the device last used, 16 pixels tall: the
 * game's com_key art where it has the button, keycaps and pad shapes built
 * at run time otherwise. 16 wide except Start and Select (ui_glyph_width). */
void ui_glyph(Canvas *c, int x, int y, UiGlyph glyph);
int ui_glyph_width(UiGlyph glyph);
/* The DS button as the game draws it (com_key), whatever the device. */
void ui_glyph_ds(Canvas *c, int x, int y, UiGlyph glyph);

/* The device last used. Starts as the keyboard, or FFTA2_UI_DEVICE
 * (glyphs.h ui_glyph_parse_device) when set, so captures are repeatable. */
void ui_set_device(UiDevice device);
UiDevice ui_device(void);
void ui_set_pad_layout(UiPadLayout pad);
UiPadLayout ui_pad_layout(void);

/* One control in the hint bar: a DS button and its label (a game message
 * when MESSAGE > 0, else ASCII). KEYS is what a click injects. */
typedef struct {
    UiGlyph glyph;
    unsigned int keys;
    int message;
    const char *ascii;
} UiHint;
/* The 16-pixel band at the bottom; HITS gets each hint's rectangle. */
int ui_hint_bar(Canvas *c, const UiHint *hints, int count, UiRect *hits);

typedef struct {
    int title_message;   /* scene title, or 0 */
    const char *title_ascii;
    long gil;            /* < 0: not shown */
} UiStatus;
/* The 16-pixel band at the top. */
void ui_status_strip(Canvas *c, const UiStatus *status);

/* Hit test helper. */
static inline int ui_hit(UiRect r, float x, float y)
{
    return x >= r.x && y >= r.y && x < r.x + r.w && y < r.y + r.h;
}

#endif
