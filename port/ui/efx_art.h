/* The world map's effect sprites (effect/common/us/c_all_worldmap.efx:
 * the map cursor, the party marker, the place and node markers) as canvas
 * images, decoded from the user's ROM (docs/formats/efx.md "0x50 sprite",
 * "0x51 sprite sequence", "0x52 texture"; tools/ffta2efx.py is the
 * oracle: its `frames` command lists every frame's texel rectangle and
 * quad origin). Images are premultiplied RGBA8 through ui_rgb555, decoded
 * once and cached; callers never free them. */
#ifndef PORT_UI_EFX_ART_H
#define PORT_UI_EFX_ART_H

#include "canvas.h"

enum { EFX_PARTS = 4 };

typedef struct {
    const UiImage *image;        /* the frame's texture (mirrored when asked) */
    UiRect src;                  /* the texel rectangle its UVs cover */
    int ax, ay;                  /* the quad's origin (vertex 0, 0) inside SRC:
                                  * one texel per 1/100 effect unit, y up */
} EfxPart;

typedef struct {
    int count;                   /* records drawn for the logical frame */
    EfxPart parts[EFX_PARTS];
} EfxFrame;

/* Logical frame FRAME of sprite resource SPRITE (key (0, 0x50, SPRITE)):
 * the FRAME-th record with flag bit 0 and the records after it up to one
 * with bit 1 (Efx_GetSpriteFrameByIndex.c:10-27;
 * Efx_DrawSpriteResourceFrame.c:76-81, :311-313). A FRAME past the
 * logical frame count wraps when LOOP is set, else takes the last
 * (Efx_GetSpriteFrameByIndex.c modes 1 and 0). MIRROR flips each part
 * about its origin. 0 on success; nonzero (no ROM, no such sprite or
 * frame, a texture format other than 6 / 7) leaves *OUT zeroed. */
int efx_worldmap_frame(int sprite, int frame, int loop, int mirror, EfxFrame *out);

/* The entry sprite sequence SEQUENCE (key (0, 0x51, SEQUENCE)) shows for
 * the element's playback state PLAYBACK (entry, progress, last frame
 * entry, end mode; element +0x259), found as
 * Efx_GetSpriteSequenceEntryForPlaybackState finds it (without its writes
 * back to the state): its sprite frame and x, y offset (effect units,
 * fx12; EfxElement_DrawSpriteResource.c:107-109). 0 on success; nonzero
 * when no entry shows (end mode 2) or the sequence does not read. */
int efx_worldmap_sequence(int sequence, const int playback[4], int *frame, int *ox, int *oy);

#endif
