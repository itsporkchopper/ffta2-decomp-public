/* Themes: one record of style choices that every window, list, text and
 * bar of a composition takes its look from, so a whole UI is restyled by
 * changing one value instead of every call.
 *
 * A theme only chooses among what the game's art already offers (frame
 * style, palette bank, vertex colour, alpha, font palette blocks) plus a
 * few plain colours for the kit's own fills. KIT_THEME_GAME is the look
 * the kit's defaults give, which follow the game; the others are the
 * kit's own arrangements of the same art, not screens the game has. */
#ifndef PORT_KIT_THEME_H
#define PORT_KIT_THEME_H

#include "kit_text.h"
#include "kit_widgets.h"
#include "kit_window.h"

typedef enum {
    KIT_ROLE_BODY,      /* ordinary text */
    KIT_ROLE_SELECTED,  /* the chosen row or a highlighted word */
    KIT_ROLE_VALUE,     /* a second column, a number */
    KIT_ROLE_TITLE,     /* a heading */
    KIT_ROLE_MUTED,     /* disabled or secondary text */
    KIT_ROLE_COUNT,
} KitRole;

typedef struct {
    const char *name;
    KitFrameStyle window;       /* frames of windows and text boxes */
    KitFrameStyle list;         /* frames of lists */
    int palette;                /* frame palette bank; -1 the game's usual */
    unsigned int color;         /* frame vertex colour as a tint; 0 none */
    int alpha;                  /* frame alpha 0..31; 0 = opaque */
    int ink[KIT_ROLE_COUNT];    /* font palette block for each role */
    int shadow;                 /* text drawn with the game's shadow pass */
    unsigned int shadow_color;  /* 0 = the glyph's own colours */
    unsigned int backdrop[2];   /* top and bottom of the backdrop gradient */
    unsigned int band;          /* hint bar and header bands */
    unsigned int gauge_fill, gauge_track;
    unsigned int accent;        /* dividers, outlines, the kit's own marks */
    int dim;                    /* black behind a modal window, 0..31 */
} KitTheme;

enum { KIT_THEME_GAME, KIT_THEME_FIELD, KIT_THEME_DUSK, KIT_THEME_GLASS, KIT_THEME_PAPER, KIT_THEME_COUNT };

/* A built-in theme (KIT_THEME_GAME for an index out of range), by index or
 * by name ("game", "field", "dusk", "glass", "paper"; NULL for no such
 * name). The records are constant: copy one to change it. */
const KitTheme *kit_theme(int index);
const KitTheme *kit_theme_named(const char *name);

/* The current theme (KIT_THEME_GAME until set; NULL resets). The pointer
 * is kept, not copied: it must outlive its use. The kit's primitives do
 * not read it; the constructors below and kit_scene's "theme" do. */
void kit_theme_set(const KitTheme *theme);
const KitTheme *kit_theme_current(void);

/* Options filled from T (NULL = the current theme), ready to adjust and
 * pass on. */
KitFrame kit_theme_frame(const KitTheme *t);
KitTextStyle kit_theme_text(const KitTheme *t, KitRole role, int align);
KitBox kit_theme_box(const KitTheme *t);
KitList kit_theme_list(const KitTheme *t);
KitHints kit_theme_hints(const KitTheme *t);

/* Whole pieces in the theme's look. */
void kit_theme_backdrop(Canvas *c, UiRect clip, UiRect r, const KitTheme *t);
/* A window frame over R with an optional heading (markup; NULL none) in
 * the title role; returns the content rect under the heading. */
UiRect kit_theme_window(Canvas *c, UiRect clip, UiRect r, const char *heading, const KitTheme *t);
/* A horizontal gauge in the theme's colours. */
void kit_theme_gauge(Canvas *c, UiRect clip, UiRect r, int value, int max, const KitTheme *t);

#endif
