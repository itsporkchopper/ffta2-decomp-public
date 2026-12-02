/* Fitted text (kit_textfit.h): ellipsis at glyph boundaries, marquee
 * scrolling, and that nothing leaves the box. */
#include <stdio.h>
#include <string.h>

#include "kit.h"
#include "kit_textfit.h"

static int checks, failures;

#define CHECK(cond, ...) \
    do { \
        checks++; \
        if (!(cond)) { \
            failures++; \
            if (failures <= 30) { \
                printf("FAIL %s:%d: ", __FILE__, __LINE__); \
                printf(__VA_ARGS__); \
                printf("\n"); \
            } \
        } \
    } while (0)

static Canvas a, b;

static int outside(const Canvas *c, UiRect r)
{
    int n = 0;
    for (int y = 0; y < UI_H; y++)
        for (int x = 0; x < UI_W; x++)
            n += (x < r.x || x >= r.x + r.w || y < r.y || y >= r.y + r.h) && c->px[y][x] != 0;
    return n;
}

static int right_edge(const Canvas *c, UiRect r)
{
    for (int x = r.x + r.w - 1; x >= r.x; x--)
        for (int y = r.y; y < r.y + r.h; y++)
            if (c->px[y][x])
                return x + 1;
    return r.x;
}

static int same_rect(const Canvas *p, UiRect pr, const Canvas *q, UiRect qr)
{
    for (int y = 0; y < pr.h; y++)
        if (memcmp(&p->px[pr.y + y][pr.x], &q->px[qr.y + y][qr.x], (size_t)pr.w * sizeof p->px[0][0]) != 0)
            return 0;
    return 1;
}

int main(int argc, char **argv)
{
    /* the marquee clock needs no ROM */
    CHECK(kit_marquee_offset(100, 100, 5) == 0 && kit_marquee_offset(50, 100, 999) == 0 && kit_marquee_offset(100, 0, 9) == 0, "fits: no scroll");
    int travel = 40, leg = KIT_MARQUEE_REST + travel * KIT_MARQUEE_STEP, previous = 0, reached = 0;
    for (int t = 0; t < leg * 4; t++) {
        int o = kit_marquee_offset(140, 100, (unsigned int)t), phase = t % (leg * 2);
        CHECK(o >= 0 && o <= travel, "offset %d in range at %d", o, t);
        if (t > 0)
            CHECK(o - previous >= -1 && o - previous <= 1, "moves a pixel at most (%d to %d at %d)", previous, o, t);
        if (phase < KIT_MARQUEE_REST)
            CHECK(o == 0, "rests at the start (%d at %d)", o, t);
        if (phase >= leg && phase < leg + KIT_MARQUEE_REST)
            CHECK(o == travel, "rests at the end (%d at %d)", o, t);
        reached += o == travel;
        previous = o;
    }
    CHECK(reached > 0 && kit_marquee_offset(140, 100, 0) == kit_marquee_offset(140, 100, (unsigned int)leg * 2), "periodic");
    CHECK(kit_marquee_offset(2000000000, 1, 4000000000u) >= 0, "huge sizes");
    CHECK(kit_text_width(NULL, NULL) == 0 && kit_text_fitted(NULL, KIT_ALL, KIT_ALL, NULL, NULL, KIT_TEXT_CLIP, 0) == -1, "null arguments");

    if (argc < 2 || kit_open(argv[1]) != 0) {
        printf("skipped the drawing part: no ROM\n");
        printf("kit_textfit_test: %d checks, %d failures\n", checks, failures);
        return failures ? 1 : 0;
    }
    static const char *const lines[] = {"The quick brown fox jumps over the lazy dog", "Sword of the {color:9}Tempest{color:0} {A} x12",
                                        "WWWWWWWWWWWWWWWWWW", "iiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiii", "{item:0}Potion{space}{space}{icon:5} and more of it"};
    KitTextStyle style = kit_text_style(0, KIT_LEFT);
    for (int k = 0; k < 5; k++) {
        const char *text = lines[k];
        int full = kit_text_width(text, &style);
        CHECK(full > 60 && full < UI_W, "line %d measures (%d)", k, full);
        /* in a box that holds it, every fit is the plain draw */
        UiRect wide = {300, 220, full, 16}; /* exactly its width: nothing is cut */
        canvas_clear(&b, 0);
        kit_text_markup(&b, KIT_ALL, wide, text, &style);
        for (int fit = 0; fit < 3; fit++) {
            canvas_clear(&a, 0);
            int rc = kit_text_fitted(&a, KIT_ALL, wide, text, &style, (KitTextFit)fit, 77);
            CHECK(rc == 0 && memcmp(&a, &b, sizeof a) == 0, "line %d fit %d: fitting text is drawn plainly", k, fit);
        }
        CHECK(kit_text_ellipsis_units(text, &style, full) == -1, "line %d needs no ellipsis at its width", k);
        /* narrower and narrower boxes, at the far side of the 16:9 canvas */
        int last_units = 1 << 30;
        for (int w = full - 1; w >= 0; w -= 7) {
            UiRect r = {330, 250, w, 16};
            canvas_clear(&a, 0);
            int rc = kit_text_fitted(&a, KIT_ALL, r, text, &style, KIT_TEXT_ELLIPSIS, 0);
            int units = kit_text_ellipsis_units(text, &style, w);
            CHECK(rc == (w > 0) && outside(&a, r) == 0, "line %d width %d: ellipsis stays in its box (rc %d)", k, w, rc);
            CHECK(units >= 0 && units <= last_units, "line %d width %d: fewer units in less room (%d after %d)", k, w, units, last_units);
            last_units = units;
            if (w >= 40) {
                /* the dots are there, whole, right after the cut text */
                canvas_clear(&b, 0);
                int edge = right_edge(&a, r), dots = kit_text_width("...", &style);
                kit_text_markup(&b, KIT_ALL, (UiRect){0, 0, 100, 16}, "...", &style);
                int dots_edge = right_edge(&b, (UiRect){0, 0, 100, 16}), bearing = 0;
                /* the dots' blank left columns may hold the last glyph's outline: compare from their first painted one */
                while (bearing < dots_edge && right_edge(&b, (UiRect){0, 0, bearing + 1, 16}) == 0)
                    bearing++;
                CHECK(edge > r.x && edge <= r.x + w, "line %d width %d: drawn edge %d", k, w, edge);
                CHECK(same_rect(&a, (UiRect){edge - dots_edge + bearing, r.y, dots_edge - bearing, 16}, &b,
                                (UiRect){bearing, 0, dots_edge - bearing, 16}) && dots > 0 && bearing < dots_edge,
                      "line %d width %d: ends with whole dots", k, w);
                /* and the text before them is the start of the full line, cut at a unit */
                canvas_clear(&b, 0);
                KitTextStyle part = style;
                part.reveal = units;
                kit_text_markup(&b, KIT_ALL, (UiRect){r.x, r.y, full, 16}, text, &part);
                int lead = edge - dots_edge + bearing - r.x;
                CHECK(lead >= 0 && same_rect(&a, (UiRect){r.x, r.y, lead, 16}, &b, (UiRect){r.x, r.y, lead, 16}) &&
                          right_edge(&b, (UiRect){r.x, r.y, full, 16}) <= r.x + w - dots + 1,
                      "line %d width %d: %d whole units before the dots", k, w, units);
            }
            /* clip: the full line cut at the box */
            canvas_clear(&a, 0), canvas_clear(&b, 0);
            rc = kit_text_fitted(&a, KIT_ALL, r, text, &style, KIT_TEXT_CLIP, 0);
            kit_text_markup(&b, r, (UiRect){r.x, r.y, full, 16}, text, &style);
            CHECK(rc == (w > 0) && memcmp(&a, &b, sizeof a) == 0, "line %d width %d: clip", k, w);
            /* marquee: the full line moved by the clock's offset, cut at the box */
            if (w > 0)
                for (int t = 0; t < 3; t++) {
                    unsigned int tick = t == 0 ? 0 : t == 1 ? (unsigned int)(KIT_MARQUEE_REST + (full - w) * KIT_MARQUEE_STEP + 5) : 97;
                    int offset = kit_marquee_offset(full, w, tick);
                    canvas_clear(&a, 0), canvas_clear(&b, 0);
                    rc = kit_text_fitted(&a, KIT_ALL, r, text, &style, KIT_TEXT_MARQUEE, tick);
                    kit_text_markup(&b, r, (UiRect){r.x - offset, r.y, full, 16}, text, &style);
                    CHECK(rc == 1 && memcmp(&a, &b, sizeof a) == 0 && outside(&a, r) == 0, "line %d width %d tick %u: marquee at %d", k, w, tick, offset);
                    if (t == 1)
                        CHECK(offset == full - w, "line %d width %d: the marquee reaches the end", k, w);
                }
        }
        /* the caller's clip bounds everything */
        UiRect r = {100, 100, full / 2, 16}, clip = {110, 104, 30, 6};
        for (int fit = 0; fit < 3; fit++) {
            canvas_clear(&a, 0);
            kit_text_fitted(&a, clip, r, text, &style, (KitTextFit)fit, 200);
            CHECK(outside(&a, clip) == 0, "line %d fit %d: clip", k, fit);
        }
        /* alignment of a cut line: the block ends at the box's right edge when right-aligned */
        KitTextStyle right = kit_text_style(0, KIT_RIGHT);
        r = (UiRect){200, 60, full * 2 / 3, 16};
        canvas_clear(&a, 0);
        kit_text_fitted(&a, KIT_ALL, r, text, &right, KIT_TEXT_ELLIPSIS, 0);
        canvas_clear(&b, 0);
        kit_text_fitted(&b, KIT_ALL, r, text, &style, KIT_TEXT_ELLIPSIS, 0);
        int shift = (r.x + r.w) - right_edge(&b, r);
        CHECK(shift >= 0 && right_edge(&a, r) >= r.x + r.w - 2 && outside(&a, r) == 0, "line %d: right-aligned ellipsis (shift %d)", k, shift);
    }
    CHECK(kit_text_fitted(&a, KIT_ALL, (UiRect){0, 0, 50, 16}, "{nonsense", &style, KIT_TEXT_ELLIPSIS, 0) == -1, "bad markup");
    canvas_clear(&a, 0);
    CHECK(kit_text_fitted(&a, KIT_ALL, (UiRect){0, 0, 50, 16}, "", &style, KIT_TEXT_ELLIPSIS, 0) == 0, "empty text");
    CHECK(kit_text_fitted(&a, KIT_ALL, (UiRect){0, 0, 50, 0}, "abc", &style, KIT_TEXT_ELLIPSIS, 0) == 0, "empty box");
    CHECK(kit_text_fitted(&a, KIT_ALL, (UiRect){600, 350, 2000000000, 16}, "abc", NULL, KIT_TEXT_MARQUEE, 0) == 0, "huge box, no style");
    CHECK(kit_text_fitted(&a, KIT_ALL, (UiRect){-2000000000, -2000000000, 30, 16}, lines[0], NULL, KIT_TEXT_ELLIPSIS, 0) == 1, "far off the canvas");
    printf("kit_textfit_test: %d checks, %d failures\n", checks, failures);
    return failures ? 1 : 0;
}
