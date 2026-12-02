/* Text that must fit a box whatever it says: names from data, the longer
 * strings of the other languages, values the host supplies. One line of
 * markup in a rect, and when it is too wide either cut with an ellipsis
 * at a glyph boundary or scrolled back and forth by the tick. */
#ifndef PORT_KIT_TEXTFIT_H
#define PORT_KIT_TEXTFIT_H

#include "kit_text.h"

typedef enum {
    KIT_TEXT_CLIP,      /* cut at the rect's edge (mid-glyph) */
    KIT_TEXT_ELLIPSIS,  /* whole glyphs, then "..." */
    KIT_TEXT_MARQUEE,   /* scroll to the end and back, resting at each end */
} KitTextFit;

enum {
    KIT_MARQUEE_REST = 60,  /* ticks at each end */
    KIT_MARQUEE_STEP = 2,   /* ticks a pixel */
};

/* The drawn width of one line of MARKUP in STYLE (its first line), 0
 * when it does not encode: the box it needs, which can be a pixel more
 * than kit_text_measure's advance. */
int kit_text_width(const char *markup, const KitTextStyle *style);
/* How far a marquee of TEXT_W in a box BOX_W wide has scrolled at TICK:
 * 0 .. TEXT_W - BOX_W, 0 when it fits. */
int kit_marquee_offset(int text_w, int box_w, unsigned int tick);
/* How many leading units (glyphs and icons) of MARKUP fit in WIDTH with
 * the ellipsis after them; -1 when the whole line fits without one. */
int kit_text_ellipsis_units(const char *markup, const KitTextStyle *style, int width);

/* Draw one line of MARKUP in R by FIT. STYLE's align applies when the
 * text fits (and to the cut text of an ellipsis); wrap is ignored. Returns
 * 1 when the text did not fit as it is (it was cut or is scrolling), 0
 * when it fits, -1 when it does not encode. Nothing outside R or CLIP. */
int kit_text_fitted(Canvas *c, UiRect clip, UiRect r, const char *markup, const KitTextStyle *style, KitTextFit fit,
                    unsigned int tick);

#endif
