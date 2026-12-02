/* Game art from the user's ROM as canvas images: UI textures, faces,
 * window frames and item icons (docs/formats/sprites.md;
 * tools/native/art_oracle.py is the test oracle).
 *
 * Images are RGBA8 0xAABBGGRR, premultiplied, palette colours through
 * ui_rgb555 so they equal the DS's output pixels. They are decoded once
 * and cached for the life of the process (one ROM, the one given to
 * romfs_open); callers never free them. Every call returns 0 on success;
 * on failure it returns nonzero and leaves *out (and the other outputs)
 * zeroed. Every read is bounds-checked against the file it comes from. */
#ifndef PORT_UI_ART_H
#define PORT_UI_ART_H

#include "canvas.h"

/* The menu/dst_bin texture NAME as UiTexture_GetOrLoad finds it: the 20
 * localized names (gUiTextureLocalizedResourceNames) from us/, any other
 * name from the shared folder (UiTexture_GetOrLoad.c:24-29). The whole
 * texture; colour 0 of the indexed formats is transparent. */
int art_ui_texture(const char *name, UiImage *out);

/* The language the localized textures load from: Language_GetResourceIndex
 * 0 "us" (the default), 1 "de", 2 "es", 3 "fr"
 * (Language_GetResourceCode.c:10-23). Images already handed out stay
 * valid; each language has its own cache. -1 for another index. */
int art_set_language(int index);
int art_language(void);

/* The same texture decoded with palette bank PALETTE: its colours start
 * PALETTE x the bank size of the texture's GX format into its palette (8,
 * 0x20, 0x200, 0x40, 0x10 bytes for formats 2, 3, 4, 1, 6;
 * UiImage_GetPaletteAddress.c:13-16, UiTextureCacheStorage.c:277-289), as
 * an image element with that palette draws (docs/formats/dsl.md "Kind 2").
 * Cached per (NAME, PALETTE). Fails for a bank past the texture's palette:
 * the game would read the next palette in VRAM; no DSL image in the ROM
 * does (ffta2dsl.py check). art_ui_texture(NAME) is unchanged: bank 0. */
int art_ui_texture_palette(const char *name, int palette, UiImage *out);

/* Rectangle INDEX (u16 x, y, w, h; UiTextureCacheStorage.c:351-358) of
 * texture NAME; an index past the last gives the last, as
 * UiTexture_GetRect does (UiTexture_GetRect.c:9-17). As stored, not
 * clipped to the texture. Fails (zeroing *OUT) for a negative index or a
 * texture without rectangles. Cached per NAME. */
int art_ui_texture_rect(const char *name, int index, UiRect *out);

/* Texture NAME with its palette read from the ROM file PALETTE_PATH, as
 * UiTexture_AddPaletteFromMemory gives a texture a palette slot from a
 * loaded file and UiImage_SetPaletteBank selects it (the slot's start, no
 * per-element bank: UiImage_GetPaletteAddress.c:11-14). The world map does
 * this with worldmap/s_01.plt, s_select.plt and Wolrd_back.plt
 * (WorldMap_Init.c:166-218, WorldMap_HandleMapViewMessage.c:101-150).
 * Colours past the file read as 0. Cached per (NAME, PALETTE_PATH). */
int art_ui_texture_palette_file(const char *name, const char *palette_path, UiImage *out);

/* Face FACE_ID of menu/face_rom/face.pak (UiTexture_RequestFaceById.c:15-16)
 * assembled as UiTexture_DrawPairedRectList draws it unmirrored: source
 * rectangle i at (dst.x, -dst.y) from the draw point, the image being the
 * pieces' bounding box. In all 283 faces the draw point is on the image's
 * bottom edge; pieces overlap in 8 faces (73, 74, 107, 108, 123, 124, 277,
 * 281), where copying in order gives the same pixels as keeping the first
 * opaque one. Entry 0 has no file and fails. */
int art_face(int face_id, UiImage *out);

/* FACE_ID's draw point inside its art_face image (*AY is the image's
 * height, the bottom edge); 0 on success. */
int art_face_anchor(int face_id, int *ax, int *ay);

/* Window frame styles. Each is the texture a window creator binds for
 * Obj_DrawWindowFrame (src/main/Obj_DrawWindowFrame.c:89-90 binds
 * window->frameTextureAddress and framePaletteAddress, set from it; :94-144
 * draws the nine pieces). The skins leave out what the drawer adds per
 * window: frameColor (vertex colour, :92; white by default,
 * Obj_InitBaseState.c:10) and frameAlpha (:91).
 *   ART_WINDOW_FRAMED  win_sys_1, framed/message windows, frameStyle 0
 *                      (Obj_CreateFramedWindow.c:142-152, :261-267)
 *   ART_WINDOW_LIST    win_sys_2, list windows, frame style 0
 *                      (Obj_CreateListWindow.c:70-72, :270-278;
 *                      Obj_GetListFrameTextureRects.c:10-21). Its right
 *                      column has no border: the game draws it open there.
 *   ART_WINDOW_FULL    win_sys_3, full-width framed windows, frameStyle 2
 *                      (Obj_CreateFramedWindow.c:153-166)
 * The palette bank is Obj_GetWindowPaletteIndex()'s 1 (every scene except
 * scene 2 submode 0 and scene 3, Obj_GetWindowPaletteIndex.c:5), or 0
 * with ART_WINDOW_FIELD. A bank past the texture's palette (win_sys_3 has
 * one) gives bank 0; the game would read the next palette in VRAM. */
enum {
    ART_WINDOW_FRAMED = 0,
    ART_WINDOW_LIST = 1,
    ART_WINDOW_FULL = 2,
    ART_WINDOW_FIELD = 0x10,
};

/* STYLE's frame as one nine-slice image for canvas_nine(c, dst, out, *src,
 * *border). The game draws nine pieces (texture rectangles 0-8, laid out
 * 3 x 3, top row first) scattered over a small texture and stretches the
 * edge and centre pieces; here the pieces are copied to their 3 x 3 cells
 * at their own size. In all three textures the corners are BORDER pixels
 * square, the edges BORDER thick, each edge piece repeats one row or
 * column and the centre is one colour, so canvas_nine's tiling gives the
 * game's stretched pixels (port/tests/art_test.c checks this). */
int art_window_skin(int style, UiImage *out, UiRect *src, int *border);

/* The 16x16 icon menus show beside item ITEM_ID's name (shop rows,
 * Shop_DrawSellItemRow.c:114; icon-text lists, MenuWidget_DrawItemIconTextListItem.c:40;
 * both via ItemIcon_CopyTextureAndGetPaletteIndex, ItemIconBankLoads.c:140-163):
 * 0x80 bytes of 4bpp texels at (ITEM_ID & 0xff) << 7 in
 * menu/icon_rom/itemicon%02d.pak (bank ITEM_ID >> 8, at most 2,
 * ItemIcon_GetBankIndex.c:4-7), 16 colours of menu/icon_rom/itemicon.plt
 * chosen by a 2-bit palette number in itemicon%02d.bhd byte 4 + (id & 0xff) / 2
 * (high nibble for odd ids). Colour 0 is transparent: the UiImage element's
 * layout flag decides that in the game (UiImage_DrawQuad.c:110-117), not
 * traced here; icons 0-634 all use colour 0 as background (607 of them at
 * the top-left pixel), 635 is a fully opaque picture and 636-767 are solid
 * colour-1 squares.
 * ITEM_ID 0..0xffff; ids above 0x2ff repeat bank 2. */
int art_item_icon(int item_id, UiImage *out);

/* Image IMAGE (0-4) of entry ENTRY of menu/atl_rom/atl.pak, the small unit
 * picture the battle turn-order strip and menus show
 * (docs/formats/sprites.md "Menu unit images"): 32 x 40, 20 4bpp tiles
 * four to a row, the entry's 16-colour palette at 0, colour 0
 * transparent. Image 0 is the still picture; 1 and 2 alternate with it
 * (MenuGraphics_UpdateUnitAnimationAndPalettes.c:48-77). ENTRY is the
 * unit's Unit_GetDataProperty 0xb3 (0xb4 for flag-1 units) less one
 * (MenuGraphics_BeginUnitResourceRead.c:24-29). Fails for an image past
 * the entry's count byte or a missing entry. */
int art_unit_image(int entry, int image, UiImage *out);

#endif
