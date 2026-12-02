/* The game's unit sprites: the animated characters of the battle map, the
 * party lineup and the menus, from char/rom/pak/UnitSst.pak, UnitCg.pak and
 * char/NaUnitAnimTable.bin (docs/formats/sprites.md "Unit sprite sets";
 * tools/ffta2sprite.py is the reference, tools/native/kit_sprite_oracle.py
 * the test oracle). Sources are src/main unless a path is given.
 *
 * A sprite set (resource R) is entry R of both paks. It holds palettes
 * (key 0xf0), a frame table (key 0xff) whose frames are pieces of texels in
 * UnitCg, and animations: for animation A, direction bank B (0, 1) and layer
 * L (0-3) a command list (key A << 8 | B << 4 | L) that the anim table's
 * mask byte announces (SpriteResource_UpdateLoads.c:139-176).
 *
 * Conventions as port/ui/art.h: images are premultiplied RGBA8 0xAABBGGRR
 * with palette colours through ui_rgb555; every call returns 0 (or a count)
 * on success and -1 on failure with its outputs zeroed; every read is
 * bounds-checked against the buffer it comes from. Sets are decoded on
 * first use and kept in a cache of KIT_SPRITE_CACHE_SETS sets (least
 * recently used goes first); a frame's texels are decoded when it is first
 * drawn. Opening another ROM (kit_open) drops the cache.
 *
 * Coordinates: a frame's pieces are placed around the frame origin (piece
 * x, y as stored; y grows down). The game draws a layer with its origin at
 * the sprite's projected position plus the command's X/Y offset plus
 * KIT_SPRITE_ORIGIN_Y on y (SpriteAnimLayer_Draw.c:93). kit_sprite_draw's
 * X, Y is that projected position; kit_sprite_frame_image's anchor is the
 * frame origin inside the image. So a frame image blitted with its anchor
 * at (X + dx, Y + KIT_SPRITE_ORIGIN_Y + dy) gives the pixels kit_sprite_draw
 * puts there for a one-layer pose. */
#ifndef PORT_KIT_SPRITE_H
#define PORT_KIT_SPRITE_H

#include "kit_draw.h"

enum {
    KIT_SPRITE_ORIGIN_Y = 8,      /* SpriteAnimLayer_Draw.c:93: projected y + 8 + offset */
    KIT_SPRITE_CACHE_SETS = 48,   /* decoded sets kept */
};

/* Number of sprite sets: the anim table's rows (324 in the ROM; both paks
 * have as many entries). -1 when no ROM is open or the table is bad. */
int kit_sprite_set_count(void);

/* ---------------------------------------------------------------- palettes */

/* Texture format code of SET's animations (animation byte 3,
 * SpriteAnimLayer_Draw.c:111-123): 0 A3I5 (GX 1), 1 A5I3 (GX 6), 2 256
 * colours with colour 0 transparent (GX 4). Taken from the set's first
 * animation in key order; no ROM set mixes codes (sprites.md). */
int kit_sprite_format(int set);
/* Bytes one palette takes for the set's format (0x40, 0x10, 0x100;
 * SpriteAnim_GetPaletteSize.c:5-14) and its colours (32, 8, 128: an 8-bit
 * texel's index range for the format; the 0x100-byte window of code 2 holds
 * 128 colours). These are the palettes a unit's palette offset selects
 * (paletteIndexOffset, SpriteAnimLayer_Update.c:203). */
int kit_sprite_palette_bytes(int set);
int kit_sprite_palette_colors(int set);
/* The key-0xf0 blob's size / kit_sprite_palette_bytes (at least 1). */
int kit_sprite_palette_count(int set);
/* Colours of palette PALETTE (blob bytes PALETTE x palette bytes on) as
 * opaque RGBA, at most MAX of them; returns the number written. */
int kit_sprite_palette(int set, int palette, unsigned int *rgba, int max);

/* ------------------------------------------------------------------ frames */

/* Frames in SET's frame table: the first piece-table offset / 8 (no game
 * code reads a count; data inference, sprites.md "Frame table"). */
int kit_sprite_frame_count(int set);
/* FRAME's pieces (x, y, width, height from the piece table,
 * SpriteAnimLayer_Draw.c:145-218), at most MAX; returns the piece count. */
int kit_sprite_frame_pieces(int set, int frame, UiRect *pieces, int max);
/* FRAME assembled as ffta2sprite.frame_image does: the pieces' bounding box,
 * each piece's texels row-major one after another (SpriteAnimLayer_Draw.c:218),
 * coloured with the palette the first op-1 command showing the frame names
 * (animations in key order; palette 0 and the set's format when none does),
 * moved PALETTE palettes on (the unit's palette offset). *AX, *AY: the frame
 * origin in the image. A frame without pieces is 1 x 1 transparent with its
 * origin at 0, 0. The image is cached with the set: valid until the set
 * leaves the cache; copy it (kit_bitmap_from) to keep it. */
int kit_sprite_frame_image(int set, int frame, int palette, UiImage *out, int *ax, int *ay);

/* -------------------------------------------------------------- animations */

/* Animation ids per set: the anim table's stride - 1 (119;
 * SpriteResource_GetAnimationTableStride.c:4). */
int kit_sprite_animation_slots(void);
/* Mask byte of ANIM in SET's row: bit layer + 4 x bank set when that layer
 * exists (SpriteResource_HasAnimationLayer.c:6-10; SpriteAnim_Create.c:26-42
 * builds the layers from it). 0 for an id the set does not have. */
int kit_sprite_layer_mask(int set, int anim);
/* Ids with a nonzero mask, ascending: how many, and the N-th. */
int kit_sprite_animation_count(int set);
int kit_sprite_animation_id(int set, int n);

typedef struct {
    int commands;         /* command count, s16 at +0 */
    int alpha_reduction;  /* byte 2: drawn alpha = (31 - this) x alpha / 31 (SpriteAnimLayer_Draw.c:56) */
    int format;           /* byte 3 */
    int length;           /* sum of the command durations: ticks one pass takes */
} KitSpriteLayer;
/* Layer LAYER of ANIM in direction bank BANK; -1 when the mask has no
 * such layer. */
int kit_sprite_layer(int set, int anim, int bank, int layer, KitSpriteLayer *out);

typedef struct {
    int op;        /* +0: 1 show frame, 5 set palette, 6 hidden, 8 event; others keep the frame (sprites.md) */
    int palette;   /* +1: palette index in 16-byte units, ops 1 and 5 */
    int duration;  /* +2: updates; 0 runs the next command in the same update */
    int z;         /* +4: depth offset of the layer's quads */
    int flags;     /* +6: bit 0 drawn, bit 1 flip X, bit 2 flip Y (XORed with the caller's) */
    int frame;     /* +7: frame, op 1 */
    int event;     /* +8: event value, op 8 */
    int x, y;      /* +10, +12: offset of the frame origin */
} KitSpriteCommand;
int kit_sprite_command(int set, int anim, int bank, int layer, int index, KitSpriteCommand *out);

/* A layer at a tick, as SpriteAnimLayer_Update leaves it after TICK + 1
 * updates with every load instant (tick 0 is the first update's result).
 * Command i runs for its duration from the sum of the durations before it;
 * zero-duration commands take effect and pass in the same update
 * (SpriteAnimLayer_Update.c:83-104, :224). Looping (animation flag 0x400,
 * SpriteAnimLayer_Update.c:99-101) starts over after LENGTH ticks, keeping
 * the frame and palette the previous pass ended with; once (LOOP 0) it
 * stops on the last command (:89-90, :104). Which animations the game
 * loops is up to the caller (MenuUnitListRuntime.c:338-341 loops 1 and
 * 0x19 in the lineup). A layer of length 0 is treated as once. */
typedef struct {
    int command;   /* index of the command showing */
    int start;     /* tick it started at, this pass */
    int frame;     /* frame shown: the last op-1 frame so far (SpriteAnimLayer_Update.c:165), -1 none yet */
    int palette;   /* palette index of the last op 1 or 5 (:169), 0 before any */
    int shown;     /* drawn: a frame, op not 6, command flag bit 0, alpha reduction under 30 (SpriteAnimLayer_Draw.c:49-58; polygons of alpha <= 1 are dropped, src/ov000/GraphicsCommandPrimitiveQueueRuntime.c:744) */
    int finished;  /* once, and every command has run (:89-90) */
} KitSpriteStep;
int kit_sprite_step(int set, int anim, int bank, int layer, unsigned int tick, int loop, KitSpriteStep *out);

/* Ticks of the longest layer of ANIM in BANK (bank 0 when BANK has no
 * layers). -1 for an animation the set does not have. */
int kit_sprite_length(int set, int anim, int bank);

/* --------------------------------------------------------------- drawing */

enum {
    KIT_SPRITE_FLIP_X = KIT_FLIP_X,   /* draw flag 2 (SpriteAnimLayer_Draw.c:81) */
    KIT_SPRITE_FLIP_Y = KIT_FLIP_Y,   /* draw flag 4 (:83) */
    KIT_SPRITE_BANK1 = 4,             /* direction bank 1 (direction & 1, SpriteAnim_ResolveDirectionBank.c) */
    KIT_SPRITE_ONCE = 8,              /* do not loop */
    KIT_SPRITE_LAYER_PALETTES = 16,   /* layers above 0 use their own palette index (animation flag 0x10000) */
};
/* The game's four facings: bank direction & 1, mirrored for 2 and 3
 * (SpriteAnim_Draw.c:36-37, SpriteAnim_ResolveDirectionBank.c). */
#define KIT_SPRITE_DIRECTION(d) ((((d) & 1) ? KIT_SPRITE_BANK1 : 0) | (((d) & 3) > 1 ? KIT_SPRITE_FLIP_X : 0))

/* Draw SET's animation ANIM at TICK with the projected position at X, Y.
 * PALETTE is the unit's palette offset (layer 0's paletteIndexOffset:
 * Unit_GetDataProperty 0x57, 0x58 for enemies; UnitActor_UpdateAnimationPaletteOffset.c,
 * MenuUnitListRuntime.c:329-330). FLAGS: KIT_SPRITE_*; PAINT's flip is
 * XORed into FLAGS' flips, its tint multiplies the colours (the instance's
 * vertex colour, SpriteInstance_SetColor) and its alpha is the instance
 * alpha (made 5-bit as the DS polygon alpha).
 *
 * As the game draws it: the bank's layers (bank 0 when BANK has none,
 * SpriteAnim_ResolveDirectionBank.c) each at its own step; a layer is
 * skipped as KitSpriteStep.shown says; its frame origin goes to X + dx,
 * Y + 8 + dy with dx, dy negated by the caller's flips (SpriteAnimLayer_Draw.c:79-93);
 * its pieces mirror about the origin column/row (pixel x -> -x) under the
 * caller's flips XOR the command's (:54, :151-173). Sets 0x8f and 0x91-0x98
 * ignore flips (SpriteAnim_ResourceDisablesDirectionFlips.c, SpriteAnim_Draw.c:51-52).
 * Every layer uses layer 0's palette unless KIT_SPRITE_LAYER_PALETTES
 * (SpriteAnim_Draw.c:58-63). Layers are composed by the command's z
 * offset, lower first, layer order among equals: the game sorts its quads
 * back to front by clip-space z, which falls as z grows (src/ov000/GraphicsCommandPrimitiveQueueRuntime.c:49, :783;
 * MTX_OrthoW.c:30, :39), so a higher z is nearer, as units lower on the
 * map are (Map_ProjectWorldPositionVector.c:6-9). Layer alpha:
 * (31 - alpha reduction) x alpha / 31.
 * Not modelled: per-piece depth (animation flag 0x80000), rotation, scale
 * and pivot, the grey vertex colour mode, fog.
 * The only clip is CLIP and the 640x360 canvas: no DS 256x192 screen
 * bound or culling (port/tests/kit_sprite_test.c checks draws past it).
 * Returns 0 when the animation exists (drawn or not), -1 otherwise. */
int kit_sprite_draw(Canvas *c, UiRect clip, int x, int y, int set, int anim, unsigned int tick, int palette,
                    int flags, KitPaint paint);

/* The box kit_sprite_draw would cover at X, Y = 0, 0 (zero when nothing is
 * shown). */
int kit_sprite_bounds(int set, int anim, unsigned int tick, int flags, UiRect *out);

/* ------------------------------------------------------- unit -> sprite set */

/* The sprite set and palette offset a unit is drawn with by default, from
 * system/rom/sysdata.pak: a unit with a template id (UnitData_GetProperty.c:25)
 * reads table 0 record TEMPLATE_ID (28 bytes; sprite +6, enemy sprite +0xa,
 * palette +0xe, enemy palette +0xf), any other unit table 1 record UNIT_TYPE
 * (its job; 72 bytes; +4, +8, +0xc, +0xd) (include/unit_data.h,
 * docs/formats/system-data.md). Indexes clamp as UnitTemplate_GetData and
 * UnitType_GetData do. ENEMY picks properties 0x55/0x58 instead of
 * 0x53/0x57 (Unit_GetDefaultSpriteResource.c, UnitActor_UpdateAnimationPaletteOffset.c).
 * Not covered: Unit_HasResettableType units (they read the type table,
 * Unit_GetDataProperty.c:14-19), the flag-driven overrides
 * (Unit_ResolveSpriteResource.c) and the alternate sprites 0x54/0x56 that
 * in-water units use for non-base animations (Unit_ResolveAnimationResource.c,
 * Unit_ResolveSpriteResourceWithFlagOverride.c). */
int kit_sprite_unit(int template_id, int unit_type, int enemy, int *set, int *palette);
/* The same unit's face and menu picture, from the same records: *FACE is
 * the face id (property 0x4f, enemy 0x50: template +2/+4, type +0/+2;
 * Unit_GetFaceTextureId.c:9, UiTexture_RequestFaceById.c: the face.pak
 * entry, 0 for a unit with no face), *MENU_ENTRY the atl.pak entry
 * (property 0xb3, enemy 0xb4: template +0x18/+0x19, type +0x3f/+0x40;
 * the value less one unless it is 0, MenuGraphics_BeginUnitResourceRead.c:24-29).
 * Either pointer may be NULL. Not covered: the flag-driven entries
 * 0xf9-0x104 of MenuGraphics_BeginUnitResourceRead.c:30-45. */
int kit_sprite_unit_art(int template_id, int unit_type, int enemy, int *face, int *menu_entry);

/* --------------------------------------------------------------- utility */

/* Drop every cached set and image. */
void kit_sprite_reset(void);

/* Parse a UnitSst/UnitCg entry pair from memory as a set (every key the
 * MASKS bytes announce, MASK_COUNT animation ids, plus 0xf0 and 0xff) and
 * decode every frame's texels. *FRAMES and *LAYERS get the counts. For
 * checking modified data; 0 when it all reads inside the buffers. */
int kit_sprite_parse(const unsigned char *sst, unsigned int sst_size, const unsigned char *cg, unsigned int cg_size,
                     const unsigned char *masks, int mask_count, int *frames, int *layers);

#endif
