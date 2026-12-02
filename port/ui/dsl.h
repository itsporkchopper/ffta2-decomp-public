/* The game's UI layout files, menu/dsl_bin/<lang>/<name>_dsl.bin, read at
 * run time from the user's ROM (docs/formats/dsl.md; tools/ffta2dsl.py is
 * the reference and, through tools/native/dsl_oracle.py, the test oracle).
 *
 * A file holds layouts; a layout holds packed element descriptors of four
 * kinds (group/number, image, text, list). This reader parses all of them
 * and draws image elements onto the one-screen canvas at one canvas pixel
 * per DS pixel. Every offset read from a file is checked against the file:
 * a bad or truncated file fails to parse, it is never read past. */
#ifndef PORT_UI_DSL_H
#define PORT_UI_DSL_H

#include "canvas.h"

/* Element kinds (dsl.md "Element descriptor", UiElementRuntime.c:184-198). */
enum { DSL_GROUP = 1, DSL_IMAGE = 2, DSL_TEXT = 3, DSL_LIST = 4 };
enum { DSL_NO_PARENT = 0xffff, DSL_NO_TEXTURE = 0xff };

/* One element descriptor, widened to int. Fields of other kinds are 0. */
typedef struct {
    /* the 16 bytes every kind starts with (dsl.md "Element descriptor") */
    int id;            /* +0: code finds elements by id (UiElement_FindById.c:9-12) */
    int parent;        /* +2: parent id, DSL_NO_PARENT for none */
    int index;         /* +4: position in the layout as stored */
    int kind;          /* +5 */
    int flags;         /* +6: bit 0 initially visible, ... */
    int x, y, w, h;    /* +8..+14, s16: screen pixels while the object sits at its origin */
    /* kind 1, group / number (dsl.md "Kind 1") */
    int match_count;   /* +16: following elements naming this one as parent */
    int number_mode;   /* +17: 1 = the following images are digits */
    int digit_rect_base; /* +18, s16 */
    int span;          /* records covered (UiElement_GetAssociatedRecordSpan.c:13-33) */
    /* kind 2, image (dsl.md "Kind 2") */
    int color1, color2;  /* +16, +17: menu_color.bin indices */
    int palette;         /* +18 minus 1, or +23 when +18 is 0 (UiImage_InitFromDescriptor.c:28-34) */
    int draw_flags;      /* +19: bit 0 mirror U, bit 1 mirror V, bits 2-3 colour mode, bits 4-5 wave */
    int texture;         /* +20: texture-name index, DSL_NO_TEXTURE for none */
    int rect;            /* +21: rectangle index in that UI texture */
    int opacity;         /* +22 */
    /* kind 4, list (dsl.md "Kind 4") */
    int cell_layout, rows, cols, track_color, thumb_color;   /* +16..+20 */
} DslElement;

/* A layout header (dsl.md "Layout", include/ui_element.h:92-101). */
typedef struct {
    int id;            /* from the file's table */
    int table_index;   /* position in that table */
    int count;         /* elements */
    int origin_x, origin_y;   /* s16 */
    int width, height;        /* u16 */
    const DslElement *elements;
} DslLayout;

typedef struct Dsl Dsl;

/* Load menu/dsl_bin/us/NAME_dsl.bin (UiDslArchivePathFormat.c:1-2,
 * UiDsl_SubmitLoadDescriptor.c:11: "menu/dsl_bin/%s/%s_dsl.bin" with the
 * language code first; the port is English, "us") through romfs_read and
 * parse it. NAME is a plain identifier shorter than 32 characters. Files
 * are parsed once and cached for the life of the process (one ROM); *OUT
 * stays valid and callers never free it. 0 on success; nonzero leaves
 * *OUT NULL. */
int dsl_open(const char *name, const Dsl **out);

/* The language dsl_open loads from: 0 "us" (the default), 1 "de", 2 "es",
 * 3 "fr" (Language_GetResourceCode.c:10-23). Files already opened stay
 * valid. -1 for another index. */
int dsl_set_language(int index);

/* Parse SIZE bytes (copied; DATA may be freed after). The caller frees the
 * result with dsl_free. 0 on success; nonzero (a field past the file, an
 * unknown element kind, a group span past its layout) leaves *OUT NULL.
 * Checks: header and table (dsl.md "File"), each layout's 12-byte header
 * and each descriptor's full kind size inside the file, texture-name
 * entries and their NUL inside the file. */
int dsl_parse(const unsigned char *data, unsigned int size, Dsl **out);
void dsl_free(Dsl *dsl);

int dsl_layout_count(const Dsl *dsl);
/* Layout by id: the first table entry with that id, as
 * UiResource_FindLayoutById's linear search returns
 * (UiResource_FindLayoutById.c:13-18). NULL when absent. */
const DslLayout *dsl_layout(const Dsl *dsl, int layout_id);
/* Element INDEX (array position, 0-based) of layout LAYOUT_ID, or NULL. */
const DslElement *dsl_element(const Dsl *dsl, int layout_id, int index);
/* The first element of layout LAYOUT_ID with id ELEMENT_ID, as
 * UiElement_FindById (UiElement_FindById.c:9-12), or NULL. Ids are not
 * indices: shop_menu layout 3's "ITEM" header is id 0x3b at index 15. */
const DslElement *dsl_find(const Dsl *dsl, int layout_id, int element_id);

int dsl_texture_count(const Dsl *dsl);
/* Name of texture id TEXTURE (an image's +20; the name table, dsl.md
 * "File", UiResource_GetTextureNameEntry.c:18-27), or NULL for
 * DSL_NO_TEXTURE or an id past the table. */
const char *dsl_texture_name(const Dsl *dsl, int texture);

/* Draw image element E of DSL with its top-left at canvas X, Y (to place a
 * whole DS screen at canvas OX, OY pass OX + e->x, OY + e->y). Nothing
 * outside CLIP or the canvas is written. As UiImage_DrawQuad draws it
 * (UiImage_DrawQuad.c:65-178, dsl.md "Kind 2"):
 *   - one quad of the element's w x h; the texture rect (art_ui_texture_rect,
 *     the index clamped to the last, UiTexture_GetRect.c:9-17) is stretched
 *     over it, each pixel sampling the texel under its centre;
 *   - draw-flag bit 0 / bit 1 mirror U / V, each cleared for a 1-pixel
 *     wide / high rect (UiImage_InitFromDescriptor.c:49-55);
 *   - the element's palette bank (art_ui_texture_palette); colour 0 is
 *     transparent (UiImage_DrawQuad.c:110-117);
 *   - vertex colours from menu/dst_bin/menu_color.bin (UiColor_Get.c:5-6)
 *     modulate the texels in 5-bit space: mode 0 all corners colour 1,
 *     mode 1 top colour 1 to bottom colour 2, mode 2 left to right
 *     (UiImage_DrawQuad.c:142-159);
 *   - no texture (DSL_NO_TEXTURE, or an id past the name table) draws the
 *     quad untextured in those colours (:123-133).
 * Not applied: wave offsets (draw-flag bits 4-5, an animation), the opacity
 * weight (+22, 0x1f in every ROM image) and the 256x192 screen clip
 * (UiElementRuntime.c:427-432). Returns 0 when drawn (or wholly clipped);
 * nonzero, drawing nothing, when E is not an image, has w or h <= 0, or its
 * texture, palette bank or rect does not load. */
int dsl_draw_image(Canvas *c, UiRect clip, int x, int y, const Dsl *dsl, const DslElement *e);

/* As dsl_draw_image, with the quad W x H instead of the element's (when
 * both are > 0; the rect stretched over it, as the game stretches it when
 * code resizes an image) and, when PALETTE_PATH is not NULL, the texture's
 * palette taken from that ROM file (art_ui_texture_palette_file), as a
 * palette slot selected with UiImage_SetPaletteBank draws it. */
int dsl_draw_image_as(Canvas *c, UiRect clip, int x, int y, int w, int h, const Dsl *dsl, const DslElement *e,
                      const char *palette_path);

/* The opaque bounds of what dsl_draw_image draws for E, relative to its
 * top-left (the label inside a header element's 40x16 rect, say), or a
 * zero rect when nothing is opaque or E does not draw. */
UiRect dsl_image_bounds(const Dsl *dsl, const DslElement *e);

#endif
