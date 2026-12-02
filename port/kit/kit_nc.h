/* The sub screen's ("engine B") menu graphics from the ROM: the tile/OAM
 * resources of menu/nc_rom/<lang>/nc.pak, the positions of
 * menu/nc_rom/<lang>/SubResPos.bin and the keyed-visual curves of
 * menu/icon_rom/icon_anim.pak (docs/formats/sprites.md "Menu graphics
 * resources (nc.pak)", "Keyed-visual curves (icon_anim.pak)";
 * tools/native/kit_nc_oracle.py is the test oracle).
 *
 * Conventions as port/ui/art.h: images are RGBA8 0xAABBGGRR, premultiplied,
 * colours through ui_rgb555; decoded once and cached for the life of the
 * process (one ROM, the one kit_open gave romfs); callers never free them.
 * Every call returns 0 on success and on failure nonzero with its outputs
 * zeroed. Every read is bounds-checked against the file it comes from.
 * Sources are src/main unless an overlay is named.
 *
 * nc.pak entries carry no type: the game picks the reader per entry
 * (MenuGraphics_BeginResourceLoad.c:13-27 reads an entry whole; one of
 * MenuGraphics_FinishResourceLoad / FinishCharacterLoad / FinishTilemapLoad /
 * FinishSpriteLoad then parses it). kit_nc_kind is that choice, baked in
 * from the loaders (kit_nc.c cites each). */
#ifndef PORT_KIT_NC_H
#define PORT_KIT_NC_H

#include "canvas.h"

/* ------------------------------------------------------------ language */

/* Language_GetResourceCode's folders (gMenuNcPakPathFmt "menu/nc_rom/%s/nc.pak"). */
enum { KIT_NC_US = 0, KIT_NC_DE = 1, KIT_NC_ES = 2, KIT_NC_FR = 3, KIT_NC_LANGS = 4 };
/* The language every later call reads; KIT_NC_US until changed. Fails for
 * a value outside 0..3 (the language is then unchanged). */
int kit_nc_set_language(int lang);
int kit_nc_language(void);

/* ------------------------------------------------------------ raw entries */

enum { KIT_NC_ENTRIES = 0x58 };
enum {
    KIT_NC_NONE = 0,
    KIT_NC_PALETTE = 1,    /* MenuGraphics_FinishResourceLoad.c:20-24: u32, u32, u32 byte count, BGR555 */
    KIT_NC_CHARACTER = 2,  /* MenuGraphics_FinishCharacterLoad.c:17-28: u32 x3, u32 byte count, tiles */
    KIT_NC_TILEMAP = 3,    /* MenuGraphics_FinishTilemapLoad.c:22-33: u32 x3, u32 byte count, u16 map */
    KIT_NC_SPRITE = 4,     /* MenuGraphics_FinishSpriteLoad.c:29-60: lists, u32, u32 byte count, texels */
};

/* The reader the game uses for ENTRY (KIT_NC_NONE outside 0..0x57). */
int kit_nc_kind(int entry);

/* Where an entry's parts are, from its bytes alone. WORDS are the leading
 * header words the loaders copy into the load state and the uploads never
 * read (palette: 2, character and tilemap: 3, sprite: 1, the word after
 * the lists; MenuGraphics_Finish*.c above). In this ROM they read as
 * colours per bank and banks (palettes) and width, height in tiles and
 * bits per pixel (characters, tilemaps): corroboration only, no reader. */
typedef struct {
    int kind;
    unsigned int words[3];
    unsigned int data_offset, data_size;   /* palette colours, tiles, map entries or sprite texels */
    unsigned int list_count;               /* sprite: lists */
    unsigned int lists_offset;             /* sprite: the first list header (4) */
} KitNcLayout;
/* Parse SIZE bytes of D as KIND. 0 when every byte the game's reader
 * reads lies inside D. Pure; the API's entries go through it. */
int kit_nc_layout(const unsigned char *d, unsigned int size, int kind, KitNcLayout *out);

/* The parsed layout of ENTRY in the current language. */
int kit_nc_entry_layout(int entry, KitNcLayout *out);

/* Palette ENTRY: *COUNT colours (byte count / 2; 256 in this ROM) as opaque
 * RGBA, and the same as stored BGR555. */
int kit_nc_palette(int entry, const unsigned int **colors, const unsigned short **bgr555, int *count);
/* Character ENTRY's tile bytes (4bpp tiles are 32 bytes, 8bpp 64). */
int kit_nc_character(int entry, const unsigned char **data, unsigned int *size);
/* Tilemap ENTRY's u16 entries (DS text BG: bits 0-9 tile, 10 flip X,
 * 11 flip Y, 12-15 palette bank of a 4bpp BG); 1024 = 32 x 32 here. */
int kit_nc_tilemap(int entry, const unsigned short **map, int *count);

/* ------------------------------------------------------------ sprites */

/* One 20-byte sprite record as MenuGraphics_FinishSpriteLoad.c:44-48 copies
 * it into the 16-byte OamSpritePart (include/oam_sprite.h:8-23): bytes 0-9
 * to x..unk_09, 11-13 to colorMode, shape, size, 15-17 to paletteIndex and
 * baseAttribute2; bytes 10, 14, 18, 19 are not copied (UNREAD). */
typedef struct {
    int x, y;                 /* s16, from the list's draw point */
    int affine;               /* attr0 bit 8 (Oam_PackTransformFlags.c:5) */
    int unk05;
    int hflip, vflip;         /* attr1 bits 12, 13 (bits 28, 29 of the packed word) */
    int double_size;          /* attr0 bit 9: double size, or hidden without affine */
    int unk09;
    int color_mode;           /* not read by the renderers: the draw call passes colorMode */
    int shape, size;          /* attr0 bits 14-15, attr1 bits 14-15 (Oam_PackShapeAndSize.c:5) */
    int palette;              /* attr2 bits 12-15 (SubOamBuffer.c:82) */
    int tile;                 /* baseAttribute2: attr2 bits 0-9, 32-byte units */
    int w, h;                 /* pixels from shape and size (DS OBJ table); 0 for shape 3 */
    unsigned char unread[4];  /* record bytes 10, 14, 18, 19 */
} KitNcSpritePart;

/* Lists in sprite ENTRY (0 when ENTRY is not a sprite entry). */
int kit_nc_sprite_lists(int entry);
/* Parts in LIST (u8 count, MenuGraphics_FinishSpriteLoad.c:37-39); 0 on failure. */
int kit_nc_sprite_parts(int entry, int list);
int kit_nc_sprite_part(int entry, int list, int part, KitNcSpritePart *out);
/* The entry's texels as uploaded to OBJ VRAM (MenuGraphics_UploadSubObjTextures.c:11-13). */
int kit_nc_sprite_texels(int entry, const unsigned char **texels, unsigned int *size);
/* Bits per pixel the game draws ENTRY with (the colorMode argument of its
 * draw calls; kit_nc.c cites them) and the OBJ palette entry it loads with
 * it. Fails for entries that are not sprite entries. */
int kit_nc_sprite_format(int entry, int *bpp, int *palette_entry);

/* List LIST of sprite ENTRY assembled from its parts as the DS draws the
 * OAM entries MenuGraphics_DrawSubSprites writes (SubOamBuffer.c:43-88):
 * 1D character mapping with 32-byte steps (DISPCNT bit 4 set, bits 20-21
 * clear: Bg_ConfigureSubLayout, GraphicsHeapSubBgCharacterRuntime.c:229-230),
 * the part's tiles from baseAttribute2 (texture uploaded at OBJ offset 0:
 * every entry's tiles end exactly at its texel count), shape/size, flips,
 * 16 colours of bank paletteIndex (4bpp) or all 256 (8bpp) of PALETTE_ENTRY
 * (-1: the entry's own, kit_nc_sprite_format), colour 0 transparent. OAM
 * entry 0 is in front, so the first part covers the later ones. Affine
 * parts are drawn untransformed (their matrix is the caller's; no part in
 * this ROM has double size). The image is the parts' bounding box;
 * *ORIGIN_X, *ORIGIN_Y is the list's draw point (dx, dy) inside it. Fails
 * for an empty list or a part outside the texels. Cached per (language,
 * entry, list, palette). */
int kit_nc_sprite(int entry, int list, int palette_entry, UiImage *out, int *origin_x, int *origin_y);
/* The same with PALETTE_OVERRIDE (0-15, or -1 for none) replacing every
 * part's bank, as DrawSubSprites' paletteOverride does (SubOamBuffer.c:60-62). */
int kit_nc_sprite_ex(int entry, int list, int palette_entry, int palette_override, UiImage *out,
                     int *origin_x, int *origin_y);

/* ------------------------------------------------------------ backgrounds */

/* TILEMAP_ENTRY drawn with CHARACTER_ENTRY's tiles and PALETTE_ENTRY as a
 * sub-engine text BG shows it: 256 x 256 (the 32 x 32 map at scroll 0;
 * the game's scroll is not applied), BPP 4 or 8, the character data
 * starting at tile TILE_BASE of the BG's character block (tiles the map
 * names outside the data are left transparent), colour 0 transparent.
 * Cached. */
int kit_nc_background_ex(int character_entry, int tilemap_entry, int palette_entry, int bpp, int tile_base,
                         UiImage *out);
/* The same for a combination the game uses (a layer of a kit_nc_scene),
 * with that layer's format and tile base; fails for combinations not in the
 * table. */
int kit_nc_background(int character_entry, int tilemap_entry, int palette_entry, UiImage *out);

/* One BG layer of a scene. */
typedef struct {
    int bg;               /* 0-3 */
    int character, tilemap, palette;   /* nc entries */
    int bpp, tile_base;
    int priority;         /* BGnCNT bits 0-1 */
    /* Where the layer's top-left sits relative to the DS screen's top-left:
     * minus the BG scroll. Every stored map is 32 x 32 tiles (256 x 256) on
     * a 256 x 256 BG, and the kit applies no scroll, so 0, 0; the DS shows
     * the layer's top 256 x 192. The game's scroll is runtime state (e.g.
     * the sub screen menu's BG2 Y scroll, MenuGraphicsSubScreenMenuRuntime.c:477-479). */
    int x, y;
} KitNcLayer;

/* The sub-screen backgrounds the game builds from nc entries (kit_nc.c
 * cites every layer). */
int kit_nc_scene_count(void);
/* Scene I: its layers composited as the DS does (lower priority value in
 * front, then lower BG number) over the backdrop (BG palette colour 0),
 * whole: 256 x 256, not cut to the DS's 256 x 192; the DS screen is its top
 * 256 x 192 (layer x, y above). Opaque. *NAME (may be NULL) is a short
 * description. */
int kit_nc_scene(int i, UiImage *out, const char **name);
int kit_nc_scene_layers(int i);
int kit_nc_scene_layer(int i, int layer, KitNcLayer *out);
/* Scene I drawn onto C with the DS screen's top-left at canvas X, Y: the
 * backdrop over the union of the layers' rectangles, then each layer at X +
 * layer.x, Y + layer.y, back to front. Nothing outside CLIP or the canvas is
 * written; there is no other clip, so it works anywhere on the 640 x 360
 * canvas and draws the layers whole. Fails (drawing nothing) on bad
 * arguments. */
int kit_nc_scene_draw(Canvas *c, UiRect clip, int i, int x, int y);

/* ------------------------------------------------------------ SubResPos.bin */

/* menu/nc_rom/<lang>/SubResPos.bin: four u32 section byte lengths, then
 * the four sections (MenuGraphics_LoadSubResourcePositions.c:34-56), read
 * as s16 values. What they place (kit_nc.c has the citations):
 *   0  the sub-screen menu / clan card, 52 values
 *      (MenuGraphicsSubScreenMenuRuntime.c:207 into
 *      gMenuGraphicsSubScreenPositionAndSpacingPrefix): [0-3] roster icon
 *      origin and steps (:369-374), [4-12] counter digit x, y and digit
 *      step (:305-336), [13-20] gauge x, y (:339-351), [21-41] digit
 *      x, y, step triples (:355-394), [42-51] text x, y (:263-264, :400-454)
 *   1  item info, 92 values (ItemInfoDetailView.c:414 into
 *      gItemInfoViewLayoutPrefix), e.g. [43-47] label row y
 *      (ItemInfoUnitLabelSprites.c:145-153), [76-77] ability icon x, y
 *      (:174); the rest are not mapped here
 *   2  the shop preview, 16 values (ov008/ShopSubDisplayPreview.c:918 into
 *      gShopPreviewGroupLabelRightX): [0] label right x (:811), [1-3] label
 *      y (:812), [4-6] category sprite x, y, y step (:628), [7] name x,
 *      [8-10] name y (:503), [11-12] result text x, y (:403, :569), [13-15]
 *      indicator x, y, x step (:773; [15] also the connector step, :700)
 *   3  the unit strip's property icons, 9 values
 *      (MenuGraphicsUnitStripDisplayRuntime.c:1354-1361 into
 *      gMenuGraphicsUnitStripPropertyIconLayout): x, y of four icon rows
 *      in the order [0,1] [4,5] [2,3] [6,7] and [8] the step between
 *      icons (:582-594) */
int kit_nc_subres_count(int section);   /* s16 values; -1 on failure */
int kit_nc_subres_value(int section, int i, int *value);

/* ------------------------------------------------------------ icon_anim curves */

/* menu/icon_rom/icon_anim.pak: 21 entries of three curves each
 * (MenuGraphics_ReadKeyedVisualPhaseCurves,
 * UnitActorStatusIconKeyedVisualRuntime.c:673-678). Visual variant V
 * (0-5) opens entries 3V, 3V+1, 3V+2 as its enter, loop and exit phases
 * (:716-747); 18-20 are opened by no code. */
enum { KIT_CURVE_SCALE = 0, KIT_CURVE_X = 1, KIT_CURVE_Y = 2 };
enum { KIT_CURVE_ENTRIES = 21, KIT_CURVE_VARIANTS = 6 };
#define KIT_CURVE_ENTRY(variant, phase) ((variant) * 3 + (phase))

int kit_curve_keys(int entry, int channel);   /* keyframe count; -1 on failure */
/* Keyframe K: *TICK the stored fx12 tick >> 12 (:658-659), *VALUE fx12. */
int kit_curve_key(int entry, int channel, int k, int *tick, int *value);
/* The channel at TICK as Curve_EvaluateChannel computes it
 * (ov000/Curve_EvaluateChannel.c:6-26, Curve_EvaluateTrack.c:8-34; the
 * keyed visual leaves the variation table and loop length zero): no keys
 * 0, one key its value, else the value of a key at TICK, linear between
 * keys (truncating division), the last value past the end. Before the
 * first key the game reads uninitialised locals; every curve in the ROM
 * starts at tick 0, and the kit gives the first value there. 0 for bad
 * arguments. The game steps TICK by 2 a frame (:636) and restarts the loop
 * phase once all three curves have ended (:637-638). */
int kit_curve_eval(int entry, int channel, int tick);

/* ------------------------------------------------------------ named lists */

/* Entries and the list indices the code draws by computed index. Other lists
 * are drawn by literal index at the cited call sites; their meaning beyond
 * the call site is not named here. */
enum {
    KIT_NC_UNIT_STRIP_SPRITES = 0x05,
    KIT_NC_SUB_MENU_SPRITES = 0x10,
    KIT_NC_ITEM_INFO_SPRITES = 0x2b,
    KIT_NC_JOB_LABELS = 0x40,   /* character atlas, never uploaded to a BG */
};
enum {
    /* entry 0x05 (MenuGraphicsUnitStripDisplayRuntime.c) */
    KIT_NC_STRIP_STATUS_ICON = 0x0f,     /* + status icon index (:444, :479) */
    KIT_NC_STRIP_PROPERTY_ICON = 0x26,   /* + property row 1-8 (:579-594) */
    KIT_NC_STRIP_DIGIT = 0x3c,           /* + decimal digit (:449-457) */
    /* entry 0x10 (MenuGraphicsSubScreenMenuRuntime.c) */
    KIT_NC_MENU_ROSTER_ICON = 0x00,      /* 0 or 1 (:367-369) */
    KIT_NC_MENU_COUNTER_DIGIT = 0x02,    /* + decimal digit (:305-336) */
    KIT_NC_MENU_GAUGE = 0x0c,            /* + counter 0-3 (:339-351) */
    KIT_NC_MENU_DIGIT = 0x10,            /* + decimal digit (:109) */
    /* entry 0x2b (ItemInfoDetailView.c, ItemInfoUnitLabelSprites.c) */
    KIT_NC_INFO_DIGIT_A = 0x04,          /* + decimal digit, glyph bank 1 (:468, :504) */
    KIT_NC_INFO_DIGIT_B = 0x0e,          /* + decimal digit, glyph bank 0 (:469, :504) */
    KIT_NC_INFO_PLUS = 0x18,             /* (:506) */
    KIT_NC_INFO_MINUS = 0x19,            /* (:511); also ability icon 0 */
    KIT_NC_INFO_ABILITY_ICON = 0x19,     /* + ItemInfo_GetAbilityIconIndex 0-3
                                            (ItemInfoAbilityDetailContent.c:254-260;
                                            ItemInfoUnitLabelSprites.c:174) */
    KIT_NC_INFO_RACE_ICON = 0x1d,        /* + ItemInfo_GetUnitStatsIconIndex 0-7
                                            (ItemInfoAbilityDetailContent.c:262-267) */
    KIT_NC_INFO_UNIT_ROW = 0x26,         /* + row; parts 5-6 show the job label
                                            (ItemInfoUnitLabelSprites.c:221-226) */
    KIT_NC_INFO_ABILITY_ROW = 0x2f,      /* + row (ItemInfoUnitLabelSprites.c:185-188) */
    KIT_NC_INFO_ITEM_ROW = 0x37,         /* + row; parts 3- (ItemInfo_DrawItemStats.c:97) */
};

/* Job label JOB (the id JobLabel_GetAtlasIndex looks up; 0-255) as a
 * 64 x 16 image: the 8 x 2 tile cell of atlas KIT_NC_JOB_LABELS the game
 * copies into OBJ tiles for item info (ItemInfoDetailView.c:206-226), in
 * bank 7 of OBJ palette 0x2a, the bank of the item info parts that show
 * those tiles. Ids not in the table give atlas cell 0, as the game does.
 * The texture path (JobLabel_CopyTexture) takes its colours from elsewhere,
 * see kit_nc.c. Cached. */
int kit_nc_job_label(int job, UiImage *out);

#endif
