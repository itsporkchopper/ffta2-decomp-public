/* Buffer layouts shared by the CPU geometry engine and the Metal rasterizer. */
#ifndef PORT_GPU3D_RASTER_H
#define PORT_GPU3D_RASTER_H

enum {
    RASTER_WIDTH = 256, RASTER_HEIGHT = 192, RASTER_TILE_SIZE = 8,
    RASTER_DEFAULT_SCALE = 2, RASTER_MAX_SCALE = 4,
    RASTER_TILE_COLS = RASTER_WIDTH / RASTER_TILE_SIZE,
    RASTER_TILE_ROWS = RASTER_HEIGHT / RASTER_TILE_SIZE,
    RASTER_WIDE_SCALE = 3, RASTER_WIDE_WIDTH = 1024, RASTER_WIDE_HEIGHT = RASTER_HEIGHT * RASTER_WIDE_SCALE,
    /* A 43-pixel margin at 3x adds 258 columns. Trim one at each edge
     * to reach 1024 with integer scaling and an exact centered DS view. */
    RASTER_WIDE_MARGIN = 43, RASTER_WIDE_CROP = 1,
    RASTER_WIDE_SPAN = RASTER_WIDTH + 2 * RASTER_WIDE_MARGIN,
    RASTER_WIDE_MAX_PIXELS = RASTER_WIDE_SPAN * RASTER_HEIGHT * RASTER_MAX_SCALE * RASTER_MAX_SCALE,
    RASTER_WIDE_TILE_COLS = (RASTER_WIDE_SPAN + RASTER_TILE_SIZE - 1) / RASTER_TILE_SIZE,
    RASTER_TILES = RASTER_WIDE_TILE_COLS * RASTER_TILE_ROWS,
    RASTER_MAX_POLYGONS = 2048, RASTER_MAX_VERTICES = 10,
    RASTER_TEXTURE_BYTES = 0x80000, RASTER_PALETTE_BYTES = 0x18000,
    RASTER_EDGE_MARKING = 0x20,
};

/* Round the crop to the nearest whole sample on each side. */
static inline unsigned int raster_wide_crop(unsigned int scale) { return (scale + 1) / 3; }
static inline unsigned int raster_wide_width(unsigned int scale)
{
    return RASTER_WIDE_SPAN * scale - 2 * raster_wide_crop(scale);
}

typedef struct {
    float x, y, z, w;    /* screen coordinates, 24-bit Z and reciprocal W */
    float r, g, b;       /* expanded RGB5 with four fractional bits */
    float s, t;
} RasterVertex;

typedef struct {
    RasterVertex v[RASTER_MAX_VERTICES];
    int n;
    unsigned int attr, tex_param, pltt_base;
    float ymin, ymax;
    int translucent, front, linear_w;
    int texel_min[2], texel_max[2]; /* Inclusive bounds of the primitive's nonrepeating UV region. */
    unsigned int texture_corners; /* Present bit and four two-bit vertex indices for rectangles. */
    float texture_density_squared; /* Bound in texels per DS pixel squared. */
} RasterPolygon;

typedef struct {
    unsigned int control, clear_color, clear_depth, alpha_ref, fog_color, fog_offset;
    unsigned char fog_density[34];
    unsigned short toon[32], edge_colors[8];
} RasterRegisters;

typedef struct {
    RasterPolygon polygon;
    unsigned short shadow_run[RASTER_HEIGHT];
} RasterPrimitive;

typedef struct {
    RasterRegisters registers;
    unsigned int w_buffer;
    unsigned char texture[RASTER_TEXTURE_BYTES], palette[RASTER_PALETTE_BYTES];
    RasterPrimitive primitives[RASTER_MAX_POLYGONS];
} RasterScene;

typedef struct {
    unsigned int offsets[RASTER_TILES + 1];
    unsigned short indices[RASTER_MAX_POLYGONS * RASTER_TILES];
} RasterTiles;

typedef struct {
    unsigned int scale, width, tile_columns, crop;
} RasterTarget;

typedef struct {
    float depth;
    unsigned int color;
    unsigned int flags;   /* opaque ID, fog, edge and back face */
    unsigned int shading; /* alpha, translucent ID and AA coverage */
} RasterSample;

#endif
