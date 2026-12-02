/* Text fitted to a box: see kit_textfit.h. */
#include "kit_textfit.h"

#include <string.h>

enum { MAX_ENCODED = 2048 };

static KitTextStyle one_line(const KitTextStyle *style)
{
    KitTextStyle s;
    if (style)
        s = *style;
    else
        memset(&s, 0, sizeof s);
    s.wrap = 0;
    s.max_lines = 1;
    s.reveal = -1;
    return s;
}

/* Where widths are measured by drawing (the kit draws from one thread). */
static Canvas scratch_canvas;

static UiRect cut(UiRect a, UiRect b)
{
    /* ui_rect_intersect works its edges in long long: x + w may pass INT_MAX */
    UiRect r = ui_rect_intersect(a, b);
    return r.w > 0 && r.h > 0 ? r : (UiRect){0, 0, 0, 0};
}

static int drawn_width(const unsigned char *encoded, int n, const KitTextStyle *s);

int kit_text_width(const char *markup, const KitTextStyle *style)
{
    unsigned char encoded[MAX_ENCODED];
    int n = markup ? kit_text_encode(markup, encoded, sizeof encoded) : -1;
    if (n <= 0)
        return 0;
    KitTextStyle s = one_line(style);
    return drawn_width(encoded, n, &s);
}

int kit_marquee_offset(int text_w, int box_w, unsigned int tick)
{
    int travel = text_w - box_w;
    if (travel <= 0 || box_w <= 0)
        return 0;
    /* rest, scroll out, rest, scroll back */
    unsigned int leg = (unsigned int)KIT_MARQUEE_REST + (unsigned int)travel * KIT_MARQUEE_STEP;
    unsigned int t = tick % (leg * 2);
    int back = t >= leg;
    if (back)
        t -= leg;
    int moved = t < KIT_MARQUEE_REST ? 0 : (int)((t - KIT_MARQUEE_REST) / KIT_MARQUEE_STEP);
    return back ? travel - moved : moved;
}

/* The width of the first UNITS units of the line: measured by drawing
 * them on a scratch strip, since a unit may be a glyph, an icon or a pen
 * move and only the drawing knows where each ends. */
static int width_of_units(Canvas *scratch, const unsigned char *encoded, int n, const KitTextStyle *style, int units)
{
    KitTextStyle s = *style;
    s.align = KIT_LEFT, s.valign = KIT_TOP, s.reveal = units, s.shadow = 0, s.alpha = 0;
    int h = s.pitch > 0 && s.pitch < UI_H ? s.pitch : 16;
    if (h < 16)
        h = 16;
    for (int y = 0; y < h; y++)
        memset(scratch->px[y], 0, sizeof scratch->px[y]);
    UiRect strip = {0, 0, UI_W, h};
    kit_text_draw(scratch, strip, strip, encoded, n, &s);
    for (int x = UI_W - 1; x >= 0; x--)
        for (int y = 0; y < h; y++)
            if (scratch->px[y][x])
                return x + 1;
    return 0;
}

/* The whole line's drawn width: its last glyph's last column lies past
 * the pen's advance, so this can be a pixel more than the measured width.
 * A line wider than the canvas is measured by its advance. */
static int drawn_width(const unsigned char *encoded, int n, const KitTextStyle *s)
{
    int advance = kit_text_measure(encoded, n, 0, s).w;
    if (advance >= UI_W)
        return advance + 1;
    int drawn = width_of_units(&scratch_canvas, encoded, n, s, -1);
    return drawn > advance ? drawn : advance;
}

static int ellipsis_units(const unsigned char *encoded, int n, const KitTextStyle *s, int width, int *dots_w)
{
    unsigned char dots[16];
    int dn = kit_text_encode("...", dots, sizeof dots);
    *dots_w = 0;
    KitTextInfo whole = kit_text_measure(encoded, n, 0, s);
    Canvas *scratch = &scratch_canvas;
    if (drawn_width(encoded, n, s) <= width)
        return -1;
    /* the dots' drawn width: a glyph's last column lies past its advance */
    *dots_w = dn > 0 ? width_of_units(scratch, dots, dn, s, -1) : 0;
    int room = width - *dots_w, lo = 0, hi = whole.units;
    /* the most units whose drawn width leaves room for the dots */
    while (lo < hi) {
        int mid = (lo + hi + 1) / 2;
        if (room > 0 && width_of_units(scratch, encoded, n, s, mid) <= room)
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}

int kit_text_ellipsis_units(const char *markup, const KitTextStyle *style, int width)
{
    unsigned char encoded[MAX_ENCODED];
    int n = markup ? kit_text_encode(markup, encoded, sizeof encoded) : -1, dots_w;
    if (n <= 0)
        return -1;
    KitTextStyle s = one_line(style);
    return ellipsis_units(encoded, n, &s, width, &dots_w);
}

int kit_text_fitted(Canvas *c, UiRect clip, UiRect r, const char *markup, const KitTextStyle *style, KitTextFit fit,
                    unsigned int tick)
{
    unsigned char encoded[MAX_ENCODED];
    int n = markup ? kit_text_encode(markup, encoded, sizeof encoded) : -1;
    if (n < 0)
        return -1;
    if (!c || n == 0 || r.w <= 0 || r.h <= 0)
        return 0;
    KitTextStyle s = one_line(style);
    UiRect bound = cut(clip, r);
    int text_w = drawn_width(encoded, n, &s);
    if (text_w <= r.w) {
        kit_text_draw(c, bound, r, encoded, n, &s);
        return 0;
    }
    if (bound.w <= 0)
        return 1;
    if (fit == KIT_TEXT_MARQUEE) {
        int offset = kit_marquee_offset(text_w, r.w, tick);
        s.align = KIT_LEFT;
        kit_text_draw(c, bound, (UiRect){r.x - offset, r.y, text_w, r.h}, encoded, n, &s);
    } else if (fit == KIT_TEXT_ELLIPSIS) {
        int dots_w = 0, units = ellipsis_units(encoded, n, &s, r.w, &dots_w);
        int shown_w = units > 0 ? width_of_units(&scratch_canvas, encoded, n, &s, units) : 0;
        /* the cut text and its dots as one block, placed by the style's align */
        int block = shown_w + dots_w, x = r.x;
        if (block < r.w && s.align == KIT_CENTER)
            x += (r.w - block) / 2;
        else if (block < r.w && s.align == KIT_RIGHT)
            x += r.w - block;
        KitTextStyle part = s;
        part.align = KIT_LEFT, part.reveal = units;
        if (units > 0)
            kit_text_draw(c, bound, (UiRect){x, r.y, shown_w > 0 ? shown_w : 1, r.h}, encoded, n, &part);
        unsigned char dots[16];
        int dn = kit_text_encode("...", dots, sizeof dots);
        part.reveal = -1;
        if (dn > 0)
            kit_text_draw(c, bound, (UiRect){x + shown_w, r.y, dots_w, r.h}, dots, dn, &part);
    } else {
        s.align = KIT_LEFT;
        kit_text_draw(c, bound, (UiRect){r.x, r.y, text_w, r.h}, encoded, n, &s);
    }
    return 1;
}
