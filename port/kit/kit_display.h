/* The game's display instances: animated node trees (.ebn) drawing texture
 * rectangles from image files (.obn): the quest title, battle start and
 * game over banners, the law violation banner, damage numbers and status
 * words (docs/formats/ebn-obn.md; tools/ffta2obn.py is the parser
 * reference, tools/native/kit_display_oracle.py the test oracle). Sources
 * are src/main unless named.
 *
 * Standalone: a ROM opened with kit_open (or romfs_open) and nothing else.
 * Files are decoded once and cached for the life of the process (one ROM);
 * callers never free what kit_obn_open, kit_ebn_open and kit_display_open
 * give. Every call returns 0 on success; on failure it returns nonzero and
 * leaves its outputs zeroed. Every read is bounds-checked against its file;
 * a file whose links, offsets or floats are out of range does not open.
 *
 * Time is the game's clock: the request window adds 0.016666668f a tick
 * (UiWindow_HandleResourceRequestDisplayMessage.c:97) and keyframe times
 * are seconds, so the API takes ticks and kit_display_clock turns them into
 * the float the game compares. */
#ifndef PORT_KIT_DISPLAY_H
#define PORT_KIT_DISPLAY_H

#include "canvas.h"

/* ------------------------------------------------------------ .obn */

/* One textured quad of an entry: s16 x, y, width, height (entry +0x8 + 8i,
 * Graphics_DrawDisplayNodeTextureRects.c:158-196). Its texels follow the
 * previous rectangle's (:159-170). */
typedef struct {
    short x, y, w, h;
} KitObnRect;

typedef struct {
    int colours;        /* +0x0 colour count (no reader counts 0 as more) */
    int selector;       /* +0x1, 0-4 */
    int gx_format;      /* the selector's textureFormat: 2, 3, 4, 1 (A3I5), 6 (A5I3) (:109-130) */
    int transparent0;   /* palette index 0 transparent (selectors 0-2) */
    int palette;        /* +0x2 * 16: bytes into the palette block */
    int texels;         /* +0x4 * 16: bytes into the texel block */
    int texel_bytes;    /* sum of w*h per rectangle at the format's bits (:160-170) */
    int rect_count;     /* +0x6 */
    const KitObnRect *rects;
    int x0, y0;         /* entry coordinates of IMAGE's top-left */
    /* The rectangles composited at their x, y in order (a later one
     * replaces an earlier one's pixels), as ffta2obn.entry_image draws
     * them: palette colours through ui_rgb555, premultiplied; colour 0
     * transparent for selectors 0-2; A3I5/A5I3 alpha (a * 255 / 7,
     * a * 255 / 31); an index past COLOURS (or the format's palette size
     * when COLOURS is 0) magenta. 0 x 0 for an entry without rectangles. */
    UiImage image;
} KitObnEntry;

typedef struct {
    const unsigned char *data;  /* the whole file */
    unsigned int size;
    int texel_offset, texel_size;      /* header +0x0, +0x2 (* 16) */
    int palette_offset, palette_size;  /* header +0x4, +0x6 (* 16) */
    int count;                         /* header +0xc */
    const KitObnEntry *entries;
    void *owned_;
} KitObn;

/* The .obn at PATH (romfs_read), cached per path. */
int kit_obn_open(const char *path, const KitObn **out);
/* The same from bytes in memory (copied); free with kit_obn_free. */
int kit_obn_parse(const unsigned char *data, unsigned int size, KitObn *out);
void kit_obn_free(KitObn *obn);
/* Entry INDEX, or NULL at or past the count (Graphics_GetDisplayResourceEntry.c:6). */
const KitObnEntry *kit_obn_entry(const KitObn *obn, unsigned int index);

/* ------------------------------------------------------------ .ebn */

/* A 0x3c-byte record: a tree node, a keyframe and a variant at once. */
typedef struct {
    unsigned int flags;        /* +0x00, the KIT_EBN_* fields below */
    float scale_x, scale_y;    /* +0x04, +0x08 */
    short tx, ty, tz;          /* +0x0c translation */
    short pre_x, pre_y;        /* +0x12 translation before rotation */
    short variant;             /* +0x16 variant id */
    short align_width;         /* +0x18 text alignment width (Text_UpdateLineListEntryScreenPosition.c:59) */
    float rotation;            /* +0x1c degrees */
    unsigned int entry;        /* +0x20 .obn entry, 0xffffffff none */
    unsigned short vertex_colour, effect_colour;  /* +0x24, +0x26 BGR555 */
    float time;                /* +0x28 keyframe time, seconds */
    unsigned short child, sibling, next_keyframe, next_variant;  /* +0x2c, +0x30, +0x34, +0x38; 0xffff none */
} KitEbnRecord;

#define KIT_EBN_STRENGTH(f) ((int)((f) & 31))        /* bits 0-4 palette effect strength */
#define KIT_EBN_MODE(f) ((int)((f) >> 5 & 15))       /* bits 5-8: 0 none, 1 add, 2 subtract, 3 multiply, 4 gray tint */
#define KIT_EBN_ALPHA(f) ((int)((f) >> 9 & 31))      /* bits 9-13 alpha 0-31 */
#define KIT_EBN_WRAP_LAST 0x00800000u   /* bit 23: wrap the clock at the node's largest keyframe time */
#define KIT_EBN_WRAP_FILE 0x01000000u   /* bit 24: wrap the clock at the file's duration */
#define KIT_EBN_HIDDEN 0x04000000u      /* bit 26: no palette buffer, not drawn */

/* A runtime node (Graphics_BuildDisplayInstanceTree.c:72-97), in build
 * order: a node, its children, then its next sibling, which is also the
 * traversal's order. Links are indices into KitEbn.nodes, -1 none. */
typedef struct {
    int id;              /* record index of the node record (Graphics_FindDisplayTreeNode.c:7) */
    int parent, first_child, next_sibling;
    int keyframes;       /* records on the +0x34 chain from the node record */
    float last_time;     /* the largest keyframe time on it */
    int palette_colours; /* palette buffer size in colours, 0 none (:50-83) */
} KitEbnNode;

typedef struct {
    const unsigned char *data;
    unsigned int size;
    float duration;                    /* header +0x4 */
    int record_count;
    const KitEbnRecord *records;
    int node_count;
    const KitEbnNode *nodes;
    char name[0x19];                   /* +0x08 .obn name; no reader */
    void *owned_;
} KitEbn;

/* The .ebn at PATH, cached per path. OBN, the .obn it is loaded with, only
 * sizes the palette buffers (KitEbnNode.palette_colours); the cache keeps
 * the sizes from the first call. */
int kit_ebn_open(const char *path, const KitObn *obn, const KitEbn **out);
/* From bytes in memory (copied); free with kit_ebn_free. OBN may be NULL
 * (no palette buffers). */
int kit_ebn_parse(const unsigned char *data, unsigned int size, const KitObn *obn, KitEbn *out);
void kit_ebn_free(KitEbn *ebn);
/* Keyframe K (0-based) of node NODE (build-order index) for VARIANT: the
 * K-th record of the +0x34 chain, replaced by the first record of its
 * +0x38 chain whose variant id is VARIANT (Graphics_TraverseAnimatedDisplayNodes.c:184-190).
 * NULL past the chain. */
const KitEbnRecord *kit_ebn_keyframe(const KitEbn *ebn, int node, int k, int variant);

/* ------------------------------------------------------------ instances */

enum { KIT_DISPLAY_MAX_NODES = 256 };

/* Where a node's texels come from. */
enum {
    KIT_TEXELS_OWN = 0,     /* the entry's own (Graphics_DrawDisplayNodeTextureRects.c:150) */
    KIT_TEXELS_SOURCE = 1,  /* the draw's source_entry: BattleVisual_GetDisplayTextureAddress */
    KIT_TEXELS_SHARED = 2,  /* entry 0x54: BattleVisual_GetSharedResourceTextureAddress.c:6 */
};

/* A node's runtime fields a caller may change (Graphics_TraverseAnimatedDisplayNodes.c:47-64). */
typedef struct {
    unsigned char alpha;          /* nodeAlpha, 31 as built */
    unsigned char control;        /* bit 0 shown (else alpha 0), bit 1 half alpha (:296-299); 1 as built */
    unsigned short entry_offset;  /* added to the keyframe's entry (:305); a digit for numbers */
    short pre_x, pre_y, tx, ty;   /* added to the interpolated translations (:277-280) */
    unsigned char texels;         /* KIT_TEXELS_* */
} KitDisplayNode;

typedef struct {
    const KitEbn *ebn;
    const KitObn *obn;
    int info;                     /* kit_display_info index, -1 */
    int node_count;               /* = ebn->node_count */
    KitDisplayNode node[KIT_DISPLAY_MAX_NODES];  /* by build order */
} KitDisplay;

/* An instance of EBN drawing from OBN, every node as built. */
int kit_display_make(const KitEbn *ebn, const KitObn *obn, KitDisplay *out);
/* Build-order index of the node whose record is ID, -1. */
int kit_display_find(const KitDisplay *d, int id);

/* The request window's clock after TICK updates (UiWindow_HandleResourceRequestDisplayMessage.c:97-102):
 * 0.016666668f added per update in float; with LOOP (start, end; end -1
 * meaning DURATION, as UiWindow_SetResourceRequestLoopRange sets) a clock
 * at or past the end goes back to the start; then clamped to DURATION.
 * 0 for a DURATION or LOOP that is not finite or past 1e5 s, or a negative
 * DURATION (files with such a duration do not open). */
float kit_display_clock(float duration, int tick, const float *loop);
/* Updates until that clock reaches DURATION, the update on which the
 * window closes (:82); 0 for the durations kit_display_clock refuses. The
 * law presentation's clock takes the same step (EventAudio_RunDelayedSoundEffectTask.c:29-32). */
int kit_display_ticks(float duration);

/* One node evaluated (Graphics_TraverseAnimatedDisplayNodes.c:147-311). */
typedef struct {
    int id;                 /* record index of the node */
    int start, end;         /* the records interpolated from and to; END -1 when START alone (:197, :217) */
    int factor;             /* fx12 0..0x1000 (:218-225), -1 without END */
    int entry;              /* .obn entry drawn, -1 none (start's entry + entry_offset, :305) */
    int tx, ty, tz, pre_x, pre_y;  /* fx12 (:199-203, :252-256, :277-280) */
    int scale_x, scale_y, rotation; /* fx12; rotation in degrees (:198, :204-205, :269-274) */
    unsigned int vertex_colour;     /* BGR555 (:307) */
    int alpha;              /* drawn alpha 0..31 (:296-311); children inherit it */
    int mode;               /* palette effect mode, 0 when START and END differ (:275) */
    int strength;           /* fx12 */
    int effect_r, effect_g, effect_b;  /* fx12 */
    int m[12];              /* node matrix, rows _00.._32, under an identity parent */
    int drawn;              /* the draw callback draws it (Graphics_DrawDisplayNodeTextureRects.c:106-108) */
    int recomputed;         /* the palette buffer is recomputed (:313) */
    int buffer_palette;     /* the draw reads the node's palette buffer (Graphics_DrawDisplayNodeTextureRects.c:142) */
} KitDisplayState;

/* Every node of D at clock TIME for VARIANT, in build order, into OUT
 * (MAX entries). Returns the node count, -1 on bad arguments. */
int kit_display_eval(const KitDisplay *d, float time, int variant, KitDisplayState *out, int max);
/* The palette the traversal writes into S's node buffer (:313-370) from
 * the entry's colours: OUT gets the entry's colour count (at most MAX),
 * returned; 0 when S is not recomputed. */
int kit_display_palette(const KitDisplay *d, const KitDisplayState *s, unsigned short *out, int max);

typedef struct {
    int variant;        /* animation variant id (Graphics_DrawDisplayInstance's third argument) */
    int source_entry;   /* .obn entry for KIT_TEXELS_SOURCE nodes; -1 their own */
    const float *loop;  /* kit_display_clock's LOOP, NULL none */
} KitDisplayDraw;

static inline KitDisplayDraw kit_display_draw_default(void)
{
    return (KitDisplayDraw){0, -1, 0};
}

/* D at TICK (kit_display_clock) with its origin at X, Y: every drawn node's
 * rectangles as quads through its matrix (scale, pre-rotation translation,
 * rotation, translation, parent; :281-304), texture under each pixel's
 * centre, vertex colour modulated, alpha, palette effect. The game draws
 * banners at the view + (128, 96) (UiWindow_DrawResourceRequestTask.c:39-43)
 * and indicators at their unit's screen point (BattleVisual_DrawActiveDisplays.c:21-23).
 * OPT NULL is kit_display_draw_default(). Nothing outside CLIP; no other
 * bound: X, Y and the nodes may land anywhere on the 640 x 360 canvas (the
 * DS screen is not modelled; KitDisplayInfo.origin_x/y say where the game
 * puts its banners). */
void kit_display_draw(Canvas *c, UiRect clip, int x, int y, const KitDisplay *d, int tick, const KitDisplayDraw *opt);

/* Graphics_SetDisplayInstanceNumber.c:16-47 on node ID and its following
 * siblings: "%d" of abs(VALUE), the ones digit in the first node, each
 * further digit in the next; a node past the digits shows a half-alpha 0
 * with PAD_FLAGS bit 1, a 0 with bit 0, else nothing. Returns the nodes
 * shown, -1 on bad arguments. */
int kit_display_set_number_at(KitDisplay *d, int id, int value, int pad_flags);
/* The same on the table's number node (node 4 of bt_num and bt_num_dmg,
 * BattleVisual_CreateNumericDisplayInstance.c:15). */
int kit_display_set_number(KitDisplay *d, int value, int pad_flags);
/* The callers' centring (BattleVisual_CreateNumericDisplayInstance.c:26-28):
 * the number node's parent moves by (-(hidden << 3)) >> 1, HIDDEN being
 * the digit nodes not shown. */
int kit_display_number_offset(int hidden);
/* BattleVisual_CreateNumericDisplayInstance.c:23-28 whole: VALUE with no
 * padding, then the parent's x offset set by kit_display_number_offset.
 * Returns the digits shown, -1 on bad arguments. */
int kit_display_number(KitDisplay *d, int value);

/* ------------------------------------------------------------ the known displays */

typedef struct {
    const char *name;
    const char *ebn_format;   /* one %s: the language code */
    const char *obn_format;
    const char *what;         /* what the game shows with it */
    const char *source;       /* the loader that pairs the two files */
    int ticks;                /* kit_display_ticks of the file's duration */
    int number_node;          /* record id of the first digit node, -1 */
    short source_nodes[3];    /* KIT_TEXELS_SOURCE node ids, -1 ends */
    short shared_nodes[2];    /* KIT_TEXELS_SHARED node ids, -1 ends */
    /* Where the game puts the instance origin, in DS screen pixels from the
     * map view, when it is a fixed point: (128, 96), the centre of the
     * 256 x 192 screen (UiWindow_DrawResourceRequestTask.c:41-42,
     * BattleVisual_DrawUnitPresentationTask.c:17-18). Data only: the draw
     * applies nothing; a caller on the 640 x 360 canvas passes its own x, y.
     * HAS_ORIGIN 0 for the indicators, drawn at their unit's screen point
     * (BattleVisual_DrawActiveDisplays.c:21-22). */
    int has_origin, origin_x, origin_y;
} KitDisplayInfo;

int kit_display_count(void);
const KitDisplayInfo *kit_display_info(int index);
/* Table index of NAME, -1. */
int kit_display_index(const char *name);
/* Display INDEX in language LANG ("us", "de", "es", "fr";
 * Language_GetResourceCode.c:12-22), its texel sources set from the table. */
int kit_display_open(int index, const char *lang, KitDisplay *out);
int kit_display_open_name(const char *name, const char *lang, KitDisplay *out);

/* A battle status indicator of KIND (BattleVisual_CreatePositionedResourceDisplay.c:21-36):
 * the table index of its display and the ST_00.obn entry its source nodes
 * draw. 0 on success, -1 for a kind the game draws nothing for. */
int kit_display_indicator(int kind, int *index, int *source_entry);

#endif
