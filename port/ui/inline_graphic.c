/* Inline graphics in game text (control code 11, font.h): the button icons
 * the game draws inside a line ("Press [A] to begin"). As
 * UiInlineGraphic_DrawQuad and Text_GetInlineGraphicWidth do
 * (src/main/TextEncodingAndInlineGraphics.c:752-839): rect
 * gUiInlineGraphicRectIndices[id] of the texture named at
 * gTextInlineGraphicsLoadTextureName ("com_key" in the USA ROM), palette
 * bank gUiInlineGraphicPaletteIndexStorage[id], the rect's width as the
 * advance. Both tables are the game's static data, read from main RAM.
 * Ids 10 and 11 are the item icons Text_LoadInlineItemIcon loads (below);
 * the animation of 0x19-0x1b (its first frame here) is not drawn the
 * game's way. */
#include "inline_graphic.h"

#include "art.h"
#include "font.h"
#include "ram.h"

enum {
    RECT_INDICES = 0x0211c338,  /* gUiInlineGraphicRectIndices */
    PALETTES = 0x0211c354,      /* gUiInlineGraphicPaletteIndexStorage */
    TEXTURE_NAME = 0x0211c370,  /* gTextInlineGraphicsLoadTextureName */
    GRAPHICS = 0x1c,            /* entries in both tables */
};

static int texture_name(char *name, int size)
{
    if (!ui_in_main_ram(TEXTURE_NAME, (unsigned int)size))
        return -1;
    for (int i = 0; i < size; i++) {
        name[i] = (char)ui_read8(TEXTURE_NAME + (unsigned int)i);
        if (!name[i])
            return i ? 0 : -1;
    }
    return -1;
}

/* Ids 10 and 11: the item icon Text_LoadInlineItemIcon loaded into slot
 * id - 10, drawn from the main-RAM copies it keeps until
 * Text_ReleaseInlineItemIconResources: 0x80 texel bytes, GX format 3,
 * 16 x 16, and their 16-colour palette, colour 0 clear
 * (src/main/TextEncodingAndInlineGraphics.c:769-780, :879-894, :918-935).
 * The advance stays the com_key rect's, as Text_GetInlineGraphicWidth
 * reads it for every id (:832-839). */
enum {
    ITEM_PALETTES = 0x021299ac, /* gTextInlineItemIconPaletteBuffers */
    ITEM_TEXELS = 0x021299b4,   /* gTextInlineItemIconTextureBuffers */
};

static void draw_item(Canvas *canvas, UiRect clip, int x, int y, unsigned int slot)
{
    uint32_t texels = ui_read32(ITEM_TEXELS + 4 * slot), palette = ui_read32(ITEM_PALETTES + 4 * slot);
    if (!ui_in_main_ram(texels, 0x80) || !ui_in_main_ram(palette, 0x20))
        return;
    unsigned int px[256];
    for (int i = 0; i < 256; i++) {
        unsigned int v = (ui_read8(texels + (uint32_t)(i >> 1)) >> ((i & 1) * 4)) & 15;
        px[i] = v ? ui_rgb555(ui_read16(palette + 2 * v)) : 0;
    }
    UiImage image = {16, 16, px};
    canvas_blit(canvas, clip, x, y, &image, (UiRect){0, 0, 16, 16});
}

static int draw(Canvas *canvas, UiRect clip, int x, int y, unsigned int id)
{
    char name[16];
    if (id >= GRAPHICS || texture_name(name, sizeof name) != 0)
        return 0;
    UiRect rect;
    if (art_ui_texture_rect(name, ui_read8(RECT_INDICES + id), &rect) != 0)
        return 0;
    if (canvas && (id == 10 || id == 11)) {
        draw_item(canvas, clip, x, y + (16 - rect.h) / 2, id - 10);
        return rect.w;
    }
    if (canvas) {
        UiImage image;
        if (art_ui_texture_palette(name, ui_read8(PALETTES + id), &image) == 0)
            canvas_blit(canvas, clip, x, y + (16 - rect.h) / 2, &image, rect);
    }
    return rect.w;
}

void inline_graphic_install(void)
{
    font_set_inline_graphic(draw);
}
