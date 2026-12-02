/* The game's own UI layouts (menu/dsl_bin, docs/formats/dsl.md) as live,
 * editable instances: every element kind drawn the way the game's UiObj
 * runtime draws it, and every property the game's code changes at run
 * time open to the caller.
 *
 *   images   UiImage_DrawQuad: rect, palette bank, mirror, vertex colours,
 *            wave, opacity weight, dimming, tint, width percent
 *   groups   visibility over a span; number groups (UiNumber_SetValue)
 *   text     UiText_DrawElement: a message, bytes or markup, palette
 *            block, alignment from the element's flags, the glyph pass
 *   lists    UiList_DrawItems: the cell layout once per item, the
 *            selected-row marker, whole-cell scrolling, the scrollbar
 *
 * A layout is copied from the ROM file when it is opened; edits change the
 * copy only. Open the same layout twice for two independent panels. */
#ifndef PORT_KIT_LAYOUT_H
#define PORT_KIT_LAYOUT_H

#include "dsl.h"
#include "font.h"
#include "kit_text.h"

typedef struct KitLayout KitLayout;

/* Called before list item ITEM's cell draws, with the cell layout reset to
 * its file state and the selected-row marker applied: set the cell's
 * texts, images and numbers for that item. Return 0 to skip the cell. */
typedef int (*KitListCell)(void *user, KitLayout *cell, int item);

enum { KIT_ELEMENT_TEXT = 192 };

/* One element's live state. E starts as the file's descriptor; change its
 * x, y, w, h, rect, palette, color1/2, draw_flags or texture freely. */
typedef struct {
    DslElement e;
    int visible;            /* flag bit 0 at open */
    int opacity;            /* weight 0..31 (image: descriptor +22) */
    int dimmed;             /* UiElement_SetDimmedWithChildren: half intensity */
    unsigned int tint;      /* UiElement_SetColor as a straight colour; 0 = none */
    int width_percent;      /* UiImage_SetWidthPercent 1..100; 0 = whole */
    const char *palette_path; /* a ROM palette file for the texture (art_ui_texture_palette_file) */
    /* text (kind 3) */
    unsigned char text[KIT_ELEMENT_TEXT];
    int text_length;
    int ink;                /* font palette block (UiText's paletteIndex) */
    /* list (kind 4) */
    int items;              /* item count; 0 draws nothing */
    int scroll_row, scroll_col;
    int selected;           /* item index, -1 none */
    int visible_rows;       /* 0 = the file's rows */
    KitListCell cell;
    void *user;
    KitLayout *cells;       /* the cell layout instance (owned), NULL until first used */
} KitElement;

/* Layout LAYOUT_ID of menu/dsl_bin/<language>/NAME_dsl.bin, the language
 * kit_set_language chose ("us" by default); the instance keeps that
 * language for its textures. 0 on success. */
int kit_layout_open(const char *name, int layout_id, KitLayout **out);
void kit_layout_free(KitLayout *l);
/* Back to the file's state (texts cleared, lists emptied). */
void kit_layout_reset(KitLayout *l);

const Dsl *kit_layout_dsl(const KitLayout *l);
const DslLayout *kit_layout_info(const KitLayout *l);
int kit_layout_count(const KitLayout *l);
/* By array index, or the first with id ID (UiElement_FindById); NULL. */
KitElement *kit_layout_at(KitLayout *l, int index);
KitElement *kit_layout_find(KitLayout *l, int id);

/* UiElement_SetVisibleWithChildren: the element and, for a group, its
 * whole span. Returns 0 when ID is not in the layout. */
int kit_layout_show(KitLayout *l, int id, int visible);
/* One element alone. */
int kit_layout_show_one(KitLayout *l, int id, int visible);
/* Opacity weight and dimming over a group's span. */
int kit_layout_opacity(KitLayout *l, int id, int opacity);
int kit_layout_dim(KitLayout *l, int id, int dimmed);

/* Text elements: encoded bytes, a game message, or kit markup. */
int kit_layout_text(KitLayout *l, int id, const unsigned char *encoded, int length);
int kit_layout_message(KitLayout *l, int id, int message);
int kit_layout_markup(KitLayout *l, int id, const char *markup);
int kit_layout_format(KitLayout *l, int id, const char *format, ...) __attribute__((format(printf, 3, 4)));

/* A number group shows VALUE (UiNumber_SetValue.c:5-21,
 * UiElementRuntime.c:21-74): right-aligned in its digit images, leading
 * blanks hidden or zero padded (PAD 1; PAD < 0 = the group's flag bit 4),
 * clamped to its digits; a negative value changes nothing. */
int kit_layout_number(KitLayout *l, int group_id, long value, int pad);

/* Image shortcuts. */
int kit_layout_rect(KitLayout *l, int id, int rect);
int kit_layout_palette(KitLayout *l, int id, int palette);
int kit_layout_percent(KitLayout *l, int id, int percent);
int kit_layout_move(KitLayout *l, int id, int x, int y);
int kit_layout_resize(KitLayout *l, int id, int w, int h);

/* Restretch a box the game builds from several image elements (IDS:
 * corners, edges, body) to TARGET, in the layout's own coordinates (the
 * ones e.x, e.y use; kit_layout_draw adds OX, OY), as port/ui shell_rebox
 * (shell_kit.h:24-30, shell_kit.c:76-118) does, per axis: an element that
 * reaches within 16 pixels of both sides of the elements' bounding box
 * keeps both distances and stretches, as the game's quads do; one near only
 * the far side keeps its distance to it; any other keeps its distance to
 * the near side; the last two keep their size. Works from the file's
 * geometry, so calling it again with another TARGET does not compound. The
 * reference draws the listed elements at once; this edits them (x, y, w,
 * h) and the next kit_layout_draw shows them, together with the rest of the
 * layout: each listed element is shown when it keeps some width and height
 * and hidden when it does not (kit_layout_draw counts an image with no
 * area as a failure). Ids that are not images are skipped. Returns the
 * elements shown. */
int kit_layout_rebox(KitLayout *l, const int *ids, int count, UiRect target);

/* A list: ITEMS items filled by CELL. */
int kit_layout_list(KitLayout *l, int id, int items, KitListCell cell, void *user);
/* Select ITEM and scroll so it is in view (whole cells, as
 * UiList_UpdateScrollOffset). */
int kit_layout_select(KitLayout *l, int id, int item);

typedef struct {
    int dx, dy;         /* added to every element (a transition's offset) */
    int opacity;        /* 0..128 over the whole layout; 0 = 128 */
    unsigned int tick;  /* drives image waves; kit_layout_draw's TICK */
    int waves;          /* apply wave offsets */
} KitLayoutDraw;

/* Draw with the DS screen's top-left at OX, OY: each element lands at
 * OX + x, OY + y, where the game shows it. Returns the number of visible
 * image elements that could not be drawn (a texture, palette bank or rect
 * that does not load; an image the game itself would not draw, w or h
 * <= 0, counts too), -1 without a layout. */
int kit_layout_draw(Canvas *c, UiRect clip, int ox, int oy, KitLayout *l, const KitLayoutDraw *options);
/* Draw with the layout's own origin (its header's origin x, y) at X, Y. */
int kit_layout_draw_at(Canvas *c, UiRect clip, int x, int y, KitLayout *l, const KitLayoutDraw *options);

/* Where element ID draws, for hit tests (same OX, OY as kit_layout_draw). */
UiRect kit_layout_element_rect(KitLayout *l, int id, int ox, int oy);
/* A list's whole rect and one item's cell (zero when out of view). */
UiRect kit_layout_list_rect(KitLayout *l, int id, int ox, int oy);
UiRect kit_layout_cell_rect(KitLayout *l, int id, int item, int ox, int oy);
/* The item under canvas X, Y, or -1. */
int kit_layout_cell_at(KitLayout *l, int id, int ox, int oy, int x, int y);

/* The 22 layout files of the ROM (ffta2dsl.py list), for enumeration. */
int kit_layout_file_count(void);
const char *kit_layout_file(int index);
/* How many layouts file NAME holds, and the id of the INDEX-th in its
 * table (-1 past the end), to walk them all. */
int kit_layout_ids(const char *name);
int kit_layout_id(const char *name, int index);

#endif
