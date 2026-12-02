/* The 3D engine (GBATEK "DS 3D Video"): the geometry engine takes the
 * game's commands (the GXFIFO at 0x04000400 and the command ports at
 * 0x04000440-0x040005ff), transforms and clips each polygon into a list;
 * SWAP_BUFFERS hands the list to the renderer, which draws it at the next
 * VBlank into the frame engine A's BG0 shows during the frame after. The
 * CPU reference: floats in the rasterizer, the DS's fixed point in the
 * matrices (the game reads some results back). */
#ifndef PORT_GPU3D_H
#define PORT_GPU3D_H

#include "gpu3d_raster.h"

typedef struct {
    RasterScene scene;
    RasterTiles tiles;
    unsigned int serial, polygon_count, tiles_used, outside, outside_textured;
} RasterInput;

/* The current 3D frame's ordered polygons and the VRAM it rendered from. */
void gpu3d_record_raster(int enabled);
void gpu3d_set_wide_scale(unsigned int scale);
const RasterInput *gpu3d_raster_input(void);
const RasterInput *gpu3d_raster_input_scaled(unsigned int scale);
const RasterInput *gpu3d_wide_input(void);
/* Draw the map environment; a plain repeating wallpaper (two identical
 * columns of quads) is repeated beyond the DS width in the wide list. */
void gpu3d_draw_environment(void (*draw)(void));

void gpu3d_reset(void);
void gpu3d_fifo(unsigned int word);                        /* a store to GXFIFO */
void gpu3d_port(unsigned int offset, unsigned int value);  /* a store to 0x04000440 + offset */
void gpu3d_vblank(void);                                   /* render a swapped list */
/* the rendered frame: 6 bits a channel (red 0-5, green 6-11, blue 12-17)
 * with alpha (0-31) per pixel; alpha 0 = nothing drawn */
extern unsigned int gpu3d_color[192][256];
extern unsigned char gpu3d_alpha[192][256];
/* reads of the result registers (0x04000600-0x040006a3); 0 when not one */
int gpu3d_read(unsigned int offset, unsigned int *value);
/* Runs fn(arg) away from the calling game context's stack (main.c sets it
 * to context_call_apart); the widened polygon pass goes through it. NULL:
 * a plain call. */
extern void (*gpu3d_call_apart)(void (*fn)(void *), void *arg);

#endif
