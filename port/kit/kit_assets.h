/* The game's art as an asset catalog: every UI texture in the ROM (named
 * or not, any language, every palette bank), the menu colour table, the
 * "memory textures" (.tex), the world map's place pictures and hidden-
 * place patches, raw palette files, the battle SpriteFrame files, the
 * named rectangles of icon families inside textures, and the counts a
 * catalog needs to enumerate faces, unit images and item icons.
 *
 * Standalone, like the rest of the kit: a ROM in (kit_open), pixels out.
 * Conventions are art.h's: images are RGBA8 0xAABBGGRR, premultiplied,
 * palette colours through ui_rgb555; they are decoded once and cached for
 * the life of the process (one ROM); callers never free them. Every call
 * returns 0 on success and on failure returns nonzero with every output
 * zeroed. Every read is bounds-checked against the file it comes from.
 * tools/native/kit_assets_oracle.py is the test oracle. */
#ifndef PORT_KIT_ASSETS_H
#define PORT_KIT_ASSETS_H

#include "canvas.h"

/* ------------------------------------------------------- languages */

/* Language_GetResourceCode's codes; the localized UI textures live in
 * menu/dst_bin/<code>/ (gUiTextureLoadLocalizedPathFmt). */
enum { KIT_LANG_US, KIT_LANG_DE, KIT_LANG_ES, KIT_LANG_FR, KIT_LANG_COUNT };
/* "us", "de", "es", "fr", or NULL. */
const char *kit_lang_code(int lang);

/* ----------------------------------------------------- UI textures */

/* Every texture NAME the game passes to UiTexture_GetOrLoad that the code
 * or data names: the 20 localized names (gUiTextureLocalizedResourceNames,
 * 0x0211d03c), the shared names of g*TextureName / *NameStorage /
 * *KeyStorage symbols and of the DSL files' texture tables, and the staff
 * roll's sroll_back and sroll_001..052. Names are in a fixed order. */
int kit_texture_name_count(void);
const char *kit_texture_name(int i);
/* 1 when NAME is one of the 20 localized names (UiTexture_UsesLocalizedPath). */
int kit_texture_name_localized(const char *name);

/* Every file in master/pc.bin with the UI texture layout (ffta2sprite.py
 * ui_texture_fit; art.c tex_parse strict), in pc.idx order (bucket, then
 * sub-entry), whether or not any known name loads it. A texture is an
 * index 0 .. kit_texture_count() - 1. */
int kit_texture_count(void);

typedef struct {
    int w, h;
    int format;          /* the file's UI format byte 0-5 (include/ui_texture_cache.h:6-12) */
    int gx;              /* GX format: 2, 3, 4 (2/4/8-bit index), 1 (A3I5), 6 (A5I3) */
    int rects;           /* rectangle count */
    int palette_bytes;
    int banks;           /* palette banks (kit_texture_image's BANK range), at least 1 */
    unsigned int size;   /* file bytes */
    int slot, sub;       /* the pc.idx bucket and its sub-entry (-1 for a one-file bucket) */
} KitTextureInfo;

int kit_texture_info(int tex, KitTextureInfo *out);
/* The texture the game loads for NAME in LANG (KIT_LANG_*): a localized
 * name from menu/dst_bin/<lang>/, any other from menu/dst_bin/
 * (UiTexture_GetOrLoad.c:24-29), resolved through pc.idx as the game does.
 * -1 when it resolves to no UI texture. */
int kit_texture_find(const char *name, int lang);
/* The texture at pc.idx bucket SLOT, sub-entry SUB (-1 for a one-file
 * bucket), or -1: how a catalog addresses the unnamed ones. */
int kit_texture_at(int slot, int sub);
/* The first known name (kit_texture_name order, languages in KIT_LANG
 * order) that loads TEX, with its language in *LANG (-1 for a shared
 * name), or NULL (and *LANG = -1) for a texture no known name loads. */
const char *kit_texture_label(int tex, int *lang);
/* Rectangle I as stored (u16 x, y, w, h; UiTextureCacheStorage.c:351-358),
 * not clipped. Unlike art_ui_texture_rect (UiTexture_GetRect's clamp) an
 * index past the last fails: a catalog wants the exact table. */
int kit_texture_rect(int tex, int i, UiRect *out);
/* The whole texture with palette bank BANK: colours from BANK x the bank
 * size of its GX format (UiImage_GetPaletteAddress.c:13-16,
 * UiTextureCacheStorage.c:277-289), as art_ui_texture_palette. Bank 0 is
 * art_ui_texture's image for any palette size. */
int kit_texture_image(int tex, int bank, UiImage *out);
/* kit_texture_find + kit_texture_image: the localized texture for any
 * language without changing art.c (which loads "us"). */
int kit_texture_lang(const char *name, int lang, int bank, UiImage *out);

/* ------------------------------------------------------ menu colours */

/* menu/dst_bin/menu_color.bin: u16 BGR555 colours, the count the file's
 * size / 2 (UiResource_FinalizeMenuColorAndIconTableLoads.c:12; the heap
 * block's size, which rounds to 4 bytes, equals the file's here). */
int kit_menu_color_count(void);
/* UiColor_Get(I) (src/main/UiColor_Get.c:3-7) as opaque RGBA. Fails (and
 * *RGBA = 0) for an I outside the table, where the game returns 0. */
int kit_menu_color(int i, unsigned int *rgba);

/* ---------------------------------------------------- memory textures */

/* A .tex file (s16 w at 0, s16 h at 2, s8 UI format at 4, s16 palette
 * bytes at 6, s32 palette offset from the texels at 8, texels at 0x10;
 * WorldMap_LoadAreaMap.c:7-16 + :150-159, AuctionBidderRuntime.c:434-452),
 * as UiTexture_CreateFromPixelBuffer + UiTexture_AddPaletteFromMemory make
 * it: the UI format through UiTexture_ResolveHardwareFormat
 * (UiTextureCacheStorage.c:200-209). Colour 0 of an index format is
 * transparent, an index past the palette is transparent (as
 * port/ui/view_travel.c area_picture), A3I5/A5I3 alpha as art.c. */
typedef struct {
    int w, h;
    int format, gx;
    int palette_bytes;
    unsigned int palette_offset;   /* from the texels */
    unsigned int size;
} KitMemTexInfo;

int kit_memtex_info(const char *path, KitMemTexInfo *out);
int kit_memtex(const char *path, UiImage *out);
/* The known .tex paths: worldmap/01..20.tex (gWorldMapTexturePathFmt,
 * WorldMap_LoadAreaMap.c:120; the areas of table 8), worldmap/Air_Line_1
 * and _2.tex, the auction's shared auction/<name> files and its two
 * localized auction/<lang>/<name> files for every language
 * (Auction_StartResourceRead, AuctionBidderRuntime.c:414-423, names
 * gAuctionResourceFileNames :954-963; 2 is AuctionMain.sbn, not a texture). */
int kit_memtex_path_count(void);
const char *kit_memtex_path(int i);

/* --------------------------------------------------------- world map */

enum { KIT_WORLDMAP_AREAS = 21 };   /* table 8 records; areas 1-20 have pictures */

/* worldmap/node_gra.bin: one 0x810-byte record per node (138, table 9):
 * u8 UI format at 4, s32 palette offset at 8 from the texels at 0x10,
 * a 32 x 48 texture and 0x200 palette bytes (WorldMap_LoadNodeGraTexture.c:8-13,
 * :42-66; port/ui/view_travel.c:327-350). Colour 0 transparent. */
int kit_node_gra_count(void);
int kit_node_gra(int node, UiImage *out);

/* The world map nodes with a hidden-place patch: table 9 byte 0x12
 * nonzero (include/world_map_data.h:46; WorldMap_BlitNodeImages.c:23). */
int kit_worldmap_patch_count(void);
int kit_worldmap_patch_node(int i);

typedef struct {
    int node, area;
    UiRect rect;   /* where the patch lands in the area picture, in pixels */
} KitMapPatch;

/* worldmap/kakusi/node%03d.bin of NODE (s16 x and width in texel bytes,
 * y, height, then height rows of width bytes; WorldMap_BlitNodeImages.c:3,
 * :32-58) decoded with its area's .tex palette as 4-bit texels. */
int kit_worldmap_patch(int node, KitMapPatch *info, UiImage *out);
/* worldmap/AREA.tex (1-20) with the patches of the area's hidden nodes
 * whose bit (node - the area's first node) is set in REVEALED blitted into
 * its texels first (WorldMap_LoadAreaMap.c:150-159, the blit at :156; patch bytes outside
 * the texels are skipped). */
int kit_worldmap_area(int area, unsigned int revealed, UiImage *out);
/* The area of NODE (table 8 first..last node), or -1. */
int kit_worldmap_node_area(int node);

/* ---------------------------------------------------- palette files */

/* A raw BGR555 palette file (the worldmap and auction .plt files,
 * menu/icon_rom/itemicon.plt; read whole, AuctionBidderRuntime.c:721-731,
 * WorldMap_Init.c:166-218): its first MAX colours as opaque RGBA in
 * RGBA[], the file's colour count in *COUNT. */
int kit_palette_file(const char *path, unsigned int *rgba, int max, int *count);
int kit_palette_path_count(void);
const char *kit_palette_path(int i);

/* ---------------------------------------------------- SpriteFrame files */

/* Battle SpriteFrame files (battle/nadircursor.bin, battle/arrow_card/
 * card.bin and arrow01..08.bin, battle/na_bin_dropitem.bin; char/NaSplash.bin
 * holds the arrows' palette; char/NaShadow.bin and NaXLShadow.bin are the
 * unit shadows). Header: u16 texel offset, texel size,
 * palette offset, palette size, layout offset (all in 16-byte blocks),
 * u16 at 0x0a (no code reads it), s16 frame count at 0x0c, s16 texture
 * kind at 0x0e (SpriteFrame_QueueTextureUpload.c:7-9,
 * SpriteFrame_QueuePaletteUpload.c:7-9, SpriteFrame_GetLayoutData.c,
 * SpriteFrame_InitRuntime.c:10-15). The layout: COUNT {u16 frame id,
 * u16 record offset from the table} then records {s32 quad count, u16
 * texel offset in blocks, u16 unread, quads {s16 x, y, w, h}}; quad k's
 * texels follow quad k-1's, one byte each; kind 0 A3I5, 1 A5I3, 2 8-bit
 * index with colour 0 transparent (SpriteFrame_DrawTransformed.c:49-101). */
int kit_cel_path_count(void);
const char *kit_cel_path(int i);
int kit_cel_count(const char *path);

typedef struct {
    int id;          /* the frame id draw calls look up (SpriteFrame_DrawTransformed.c:49-55) */
    int quads;
    int x, y;        /* the image's top-left relative to the draw point (unflipped) */
    int kind;        /* texture kind 0-2 */
} KitCel;

/* Frame INDEX (table order) of PATH as SpriteFrame_DrawTransformed draws
 * it unflipped: every quad at (x, y) from the draw point, the image being
 * the quads' bounding box, later quads over earlier ones. PALETTE_PATH
 * names the SpriteFrame file whose palette is used (NULL: PATH's own);
 * the game draws the arrow and card frames with char/NaSplash.bin's
 * (BattleVisual_LoadArrowFrame.c:50, Battle_LoadArrowFrameFromTilePositions.c:17,
 * BattleContextRuntime.c:107-109). */
int kit_cel(const char *path, int index, const char *palette_path, KitCel *info, UiImage *out);

/* ------------------------------------------- icons inside textures */

/* Digit families: rect base + digit is digit D (UiNumber_UpdateDigitImages,
 * UiElementRuntime.c:66: base + character - '0'). The texture comes from
 * the layout's image element; the base from the call or the DSL group. */
enum {
    KIT_DIGITSET_FIGURE,        /* com_figure 0: 8 x 10 (level, HP, MP; UiWindowUnitFaceText.c:179, :195) */
    KIT_DIGITSET_FIGURE_MID,    /* com_figure 12: 8 x 8 (max HP / MP; UiWindowUnitFaceText.c:213, :233) */
    KIT_DIGITSET_FIGURE_SMALL,  /* com_figure 24: 6 x 8 (prices, counts; ov007 MenuWidget_DrawIconTextListItem.c:51) */
    KIT_DIGITSET_SAVE,          /* Save_Load 33 (slot, play time: DSL Data layout 1, ov009 SaveMenuRuntime.c:162-164) */
    KIT_DIGITSET_PARTY,         /* Hensei_4bit 13 (ability progress: DSL hensei, ov011 PartyMenu_UpdateAbilityListRow.c:46) */
    KIT_DIGITSET_BATTLE,        /* bt_battle_status 3: 10 x 12 (hit preview; UiWindow_HandleNumberPairMessage.c:58,
                               * UiWindow_SetFixedPointValue.c:20) */
    KIT_DIGITSET_COUNT,
};
const char *kit_digit_texture(int family);
int kit_digit_base(int family);
/* Digit D (0-9) of FAMILY: the whole texture ("us", palette bank BANK) in
 * *IMAGE and the digit's rectangle in *RECT. The bank is each image
 * element's own (DSL palette byte, docs/formats/dsl.md "Kind 2"): for
 * example Save_Load digits draw with 0, the save screen's com_figure
 * digits with 3 (DSL Data layout 1 ids 0x45, 0x47). */
int kit_digit_image(int family, int digit, int bank, UiImage *image, UiRect *rect);

/* Single icons by role, each the (texture, rect, palette bank) the cited
 * code or DSL element draws. */
enum {
    KIT_ICON_SCROLL_ARROW,     /* com_figure 0x26, bank 0: the up arrow; down is it flipped in V
                                * (UiScrollbar_Draw.c:84-127, bank 0 at :96) */
    KIT_ICON_CHOICE,           /* win_misk 0, an unselected choice (Obj_DrawChoiceIndicators.c:66-79); bank
                                * Obj_GetWindowPaletteIndex() (Obj_GetChoiceIndicatorDrawInfo.c:20-23): the text
                                * override, else 0 in scene 3 and scene 2 submode 0, else 1
                                * (Obj_GetWindowPaletteIndex.c:5). Here 1 */
    KIT_ICON_CHOICE_SELECTED,  /* win_misk 1, the selected choice (Obj_DrawChoiceIndicators.c:53-65); bank 1 */
    KIT_ICON_EVENT_CAP,        /* win_event 0, the side-sliding message window's end cap, bank 0
                                * (Obj_CreateSideSlidingMessageWindow.c:42, :117-138, :145) */
    KIT_ICON_EVENT_BODY,       /* win_event 1, its body, stretched (:43, :106-116) */
    KIT_ICON_MESSAGE_MARKER,   /* win_event 2, the bouncing message marker, bank 1 (ObjMessageMarker.c:308, :316-319) */
    KIT_ICON_RANGE_FLAT,       /* bt_battle_status 0x12, range tile, flat (Map_InitTileHighlightGeometry.c:24-44); */
    KIT_ICON_RANGE_SLOPE,      /* 0x13, sloped (tile bit 6) */
    KIT_ICON_RANGE_STEEP,      /* 0x14, sloped with bit 8. Range banks: 0xe (mode 1), 0x15 (2), 0x1c (3)
                                * plus a phase, highlightGrid[1] >> 3 (Map_ApplyTileHighlightPalette.c:19-28);
                                * here mode 1, phase 0 */
    KIT_ICON_CURSOR_FLAT,      /* bt_battle_status 0x15, the map cursor tile (Map_InitCursorTileGeometry.c:15-34),
                                * bank 5 (Map_ConfigureCursorTileTexture.c:30-31) */
    KIT_ICON_CURSOR_SLOPE,     /* 0x16 */
    KIT_ICON_CURSOR_STEEP,     /* 0x17 */
    KIT_ICON_UNIT_GAUGE,       /* bt_win_gauge 2, bank 1: the left status window's vertical gauge, filled
                                * from the bottom (DSL bt_status layout 1 id 0x1e; UiWindowUnitFaceText.c:24,
                                * :256-279) */
    KIT_ICON_HIT_GAUGE,        /* bt_win_gauge 7, bank 5: the hit preview's percent bar (DSL bt_status layout 3
                                * id 3; UiWindow_SetPercentAndValue.c:50-58) */
    KIT_ICON_PARTY_GAUGE_CAP,  /* Hensei_4bit 3, bank 3: the gauge's left cap, the right one flipped
                                * (DSL hensei layout 0xa ids 7, 0xa) */
    KIT_ICON_PARTY_GAUGE_TRACK,/* Hensei_4bit 4, bank 3: its track (id 9) */
    KIT_ICON_PARTY_GAUGE_FILL, /* Hensei_4bit 5, bank 4: its fill (id 0xb; UiElement_SetAssociatedImageWidthPercent.c:7-8) */
    KIT_ICON_ABILITY_A,        /* Hensei_4bit 0, bank 0: an A-ability (ov011 PartyMenu_UpdateAbilityCategoryRow.c:30-59) */
    KIT_ICON_ABILITY_R,        /* Hensei_4bit 1, bank 0: category 0x63 */
    KIT_ICON_ABILITY_P,        /* Hensei_4bit 2, bank 1: category 0x64 */
    KIT_ICON_COUNT,
};
/* ICON's texture name, rect index and palette bank. */
int kit_icon(int icon, const char **texture, int *rect, int *bank);
/* The icon's texture ("us", its bank) and its rectangle. */
int kit_icon_image(int icon, UiImage *image, UiRect *rect);

/* shop_menu category tab CATEGORY (1-8): 0x34 + 2 (CATEGORY - 1) on the
 * selected tab, one more on the others (ItemSelectCategoryPanel.c:173-184;
 * eight tab slots, :58-67). -1 outside 1-8. */
int kit_shop_tab_rect(int category, int selected);
/* Hensei_Item_Tab bank tab TAB (0-7): 2 TAB active, 2 TAB + 1 inactive
 * (DSL hensei_item layout 0x10 elements 0x08-0x1e; ov011
 * PartyMenu_InitializeBankTabsPanel.c:40-55, PartyMenu_LayoutBankTabs.c:111-122). */
int kit_bank_tab_rect(int tab, int active);

/* status_icon: the table gUnitActorFirstStatusIconFlag (0x0211e1f8, 3-byte
 * rows {status flag, rect, palette selector}, ended by flag 0x49;
 * UnitActorStatusIconKeyedVisualRuntime.c:6-10, :1037-1062) read from the
 * ROM's ARM9 image (kit_static). The selector picks palette bank 0 or 1
 * (base + the bank size, :221-223, :247-251; UiTextureCacheStorage.c:366). */
int kit_status_icon_count(void);
int kit_status_icon_row(int i, int *flag, int *rect, int *bank);
/* UnitActor_GetStatusIconIndex (:414-445): FLAG's rect, flag 0x15 by its
 * COUNTER (<= 1: +2, 2: +1, else +0); -1 (and *BANK 0) for a flag not in
 * the table. */
int kit_status_icon_for_flag(int flag, int counter, int *bank);
/* status_icon ("us") with palette bank BANK, and rect RECT. */
int kit_status_icon_image(int rect, int bank, UiImage *image, UiRect *r);

/* ------------------------------------------------- asset counts */

/* Faces: art_face ids 1 .. kit_face_count() (menu/face_rom face.pak
 * entries with a file; entry 0 has none). */
int kit_face_count(void);
/* menu/atl_rom/atl.pak entries (art_unit_image ENTRY 0 .. n-1) and each
 * entry's image count (the count byte at 0x20, art_unit_image IMAGE). */
int kit_unit_entry_count(void);
int kit_unit_image_count(int entry);
/* Distinct item icons: art_item_icon ids 0 .. n-1 (three banks of
 * itemicon%02d.pak, 0x80 bytes an icon, at most 256 a bank;
 * ItemIcon_GetBankIndex.c:4-7). Ids past n repeat bank 2. */
int kit_item_icon_count(void);

#endif
