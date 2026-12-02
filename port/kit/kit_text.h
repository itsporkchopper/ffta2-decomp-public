/* Text in the game's font: one renderer for every way the game draws a
 * string (docs/formats/text.md, font.md).
 *
 * It understands the whole encoding. Glyphs; line ends (codes 0 and 8);
 * pages (code 1); colour changes (code 5, as window text honours them);
 * substitutions (code 10, through a caller's hook); inline graphics (code
 * 11: the button icons of com_key, the two item-icon slots, the animated
 * ids); pen moves (codes 12, 13, 15). The window-flow codes (2-4, 6, 7, 9,
 * 14) take no space, as in the game.
 *
 * On top of what the game does it can wrap at spaces, align, reveal a
 * prefix (the typewriter), draw the "glyph pass" second copy and recolour.
 * The tables for inline graphics are the game's own, read from the ROM's
 * ARM9 image (gUiInlineGraphicRectIndices and friends,
 * UiInlineGraphicLookupTables.c). */
#ifndef PORT_KIT_TEXT_H
#define PORT_KIT_TEXT_H

#include "canvas.h"

enum { KIT_LEFT, KIT_CENTER, KIT_RIGHT };
enum { KIT_TOP, KIT_MIDDLE, KIT_BOTTOM };

/* Font palette blocks by the game's use of them
 * (Text_SelectFontPaletteForScene.c; Obj_DrawChoiceIndicators.c): */
enum {
    KIT_INK_DEFAULT = 0,     /* block 0: the scene's default */
    KIT_INK_MESSAGE = 8,     /* message window rows */
    KIT_INK_SELECTED = 9,    /* the selected choice */
    KIT_INK_LIST_EXTRA = 12, /* a list's second column */
};

/* Bytes that replace substitution ID (code 10's argument); NULL for none. */
typedef const unsigned char *(*KitSubstitute)(void *user, unsigned int id, int *length);

typedef struct {
    int ink;                    /* font palette block (font.h font_draw's PALETTE) */
    const unsigned int *colors; /* or four premultiplied colours for glyph values 0-3 (0 unused) */
    int align;                  /* KIT_LEFT / CENTER / RIGHT, each line within the rect */
    int valign;                 /* KIT_TOP / MIDDLE / BOTTOM, the block within the rect */
    int wrap;                   /* break lines at spaces to fit the rect's width */
    int pitch;                  /* line pitch; 0 = 16, the game's */
    int max_lines;              /* 0 = no limit */
    int reveal;                 /* glyphs and icons shown, counted over the page; < 0 all */
    int shadow;                 /* the glyph pass (Text_DrawEncodedRun.c:34-39): a copy at +1,+1 behind */
    unsigned int shadow_color;  /* its colour for every glyph value; 0 = the glyph's own colours */
    int page;                   /* which page of the message (code 1 ends a page) */
    int keep_colors;            /* ignore code 5 */
    int alpha;                  /* 0 = opaque; else 1..255 over the whole text */
    unsigned int tick;          /* for the animated inline graphics */
    int item_icons[2];          /* item ids shown by inline graphics 10 and 11 */
    KitSubstitute substitute;
    void *user;
    /* skip inline graphics (code 11): neither drawn nor measured nor
     * counted for REVEAL, as port/ui widgets.c:295-320 strips them from
     * hint labels the button glyph already stands beside; 0 keeps them */
    int no_inline;
} KitTextStyle;

/* All zero is the default: block 0, left, top, one line per line end. */
static inline KitTextStyle kit_text_style(int ink, int align)
{
    KitTextStyle s = {0};
    s.ink = ink, s.align = align, s.reveal = -1, s.valign = KIT_MIDDLE;
    return s;
}

typedef struct {
    int w, h;       /* the block's size: widest line, lines x pitch (16 high for one line) */
    int lines;
    int units;      /* glyphs and icons on the page (the reveal count that shows all) */
    int pages;      /* pages in the message */
    UiRect box;     /* where the block was drawn (kit_text_draw); zero from kit_text_measure */
} KitTextInfo;

/* Lay out LENGTH encoded bytes for a rect WIDTH wide (only wrapping uses
 * it) without drawing. */
KitTextInfo kit_text_measure(const unsigned char *encoded, int length, int width, const KitTextStyle *style);
/* Draw them in R; nothing outside CLIP is written. */
KitTextInfo kit_text_draw(Canvas *c, UiRect clip, UiRect r, const unsigned char *encoded, int length,
                          const KitTextStyle *style);
/* A game message by id (group x 1000 + index, text.md). */
KitTextInfo kit_text_message(Canvas *c, UiRect clip, UiRect r, int message, const KitTextStyle *style);
/* Markup (below). */
KitTextInfo kit_text_markup(Canvas *c, UiRect clip, UiRect r, const char *markup, const KitTextStyle *style);
/* printf into markup. */
KitTextInfo kit_text_format(Canvas *c, UiRect clip, UiRect r, const KitTextStyle *style, const char *format, ...)
    __attribute__((format(printf, 5, 6)));

/* A row placed glyph by glyph, as the game's TextObject keeps it (a slot's
 * x offset and palette per glyph; port/ui textwin.h:100, textwin.c:415-428):
 * GLYPHS[i] (COUNT bytes) with its top-left at X + XOFF[i], Y in font block
 * INKS[i]. XOFF NULL sets each glyph after the last by its width; INKS NULL
 * draws every glyph in INK. A control byte ((b & 0xc0) == 0xc0) or byte 0
 * is skipped, as the reference skips what font_draw would read as a code.
 * The reference draws one ink per row (TextRow's palette[] is carried
 * there, unused); per-glyph inks are the kit's. Nothing outside CLIP is
 * written. Returns the glyphs placed: skipped bytes and glyphs whose ink
 * is not a font block do not count, glyphs off the canvas do (C NULL
 * counts without drawing). */
int kit_text_glyphs(Canvas *c, UiRect clip, int x, int y, const unsigned char *glyphs, const int *xoff, const int *inks,
                    int count, int ink);

/* Markup to encoded bytes. ASCII goes through text_encode_ascii (a
 * character the font lacks becomes '?'); "\n" ends a line; and in braces:
 *   {A} {B} {X} {Y} {R}   the DS button's inline graphic (ids 4, 5, 6, 7, 9)
 *   {icon:N}              inline graphic N
 *   {item:0} {item:1}     the item icon slots (inline graphics 10, 11)
 *   {color:N}             following glyphs in font palette block N
 *   {sub:N}               substitution N
 *   {left:N} {right:N}    move the pen
 *   {space}               the 6-pixel fixed space
 *   {page}                end the page
 *   {msg:ID}              the game message ID, spliced in
 *   {glyph:N}             glyph byte N
 *   {{                    a brace
 * Returns the encoded length, or -1 when it does not fit or a tag is
 * malformed. No terminator is written. */
int kit_text_encode(const char *markup, unsigned char *out, int capacity);

/* One inline graphic (code 11's ID) as the game draws it: its width, and
 * drawn with its top-left at X, Y when C is set. TICK animates ids
 * 0x19-0x1b; ITEM_ICONS (or NULL) gives slots 10 and 11 their items. */
int kit_inline_graphic(Canvas *c, UiRect clip, int x, int y, unsigned int id, unsigned int tick,
                       const int *item_icons);
enum { KIT_INLINE_GRAPHICS = 0x1c };

/* Give port/ui/font.c the same inline graphics (font_set_inline_graphic),
 * so font_draw and font_measure agree with the kit. kit_open does this. */
void kit_text_install_inline_graphics(void);

/* The font's 16x16 glyph GLYPH in INK as an image (cached), for use as a
 * picture (a drop cap, a key label). 0 on success. */
int kit_glyph_image(unsigned int glyph, int ink, UiImage *out);

#endif
