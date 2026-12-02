/* Exercise the geometry command ports and the software rasterizer. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "battle_wide.h"
#include "gpu3d.h"
#include "io.h"
#include "vram.h"

#ifdef GPU3D_TEST_METAL
#include <SDL3/SDL.h>
#include "raster_metal.h"

static int metal_failures;

static void render_checked(void)
{
    gpu3d_vblank();
    metal_failures += raster_metal_verify() != 0;
}

#define gpu3d_vblank render_checked
#endif

unsigned char io_regs[IO_SIZE] __attribute__((aligned(4)));
static unsigned char texture[0x20000], texture_info[0x20000], palette[0x4000];
static int textures_mapped;

VramPlace vram_place(int bank)
{
    if (textures_mapped && bank == VRAM_A)
        return (VramPlace){.use = VRAM_TEXTURE};
    if (textures_mapped && bank == VRAM_B)
        return (VramPlace){.use = VRAM_TEXTURE, .slot = 1};
    if (textures_mapped && bank == VRAM_E)
        return (VramPlace){.use = VRAM_TEXPAL};
    return (VramPlace){ .use = VRAM_OFF };
}

unsigned char *vram_bank(int bank)
{
    if (textures_mapped && bank == VRAM_A)
        return texture;
    if (textures_mapped && bank == VRAM_B)
        return texture_info;
    if (textures_mapped && bank == VRAM_E)
        return palette;
    fprintf(stderr, "untextured quad accessed VRAM bank %d\n", bank);
    abort();
}

size_t vram_bank_size(int bank)
{
    return bank <= VRAM_B ? sizeof texture : bank == VRAM_E ? sizeof palette : 0;
}

static void command(unsigned int op, unsigned int value)
{
    gpu3d_port((op - 0x10) * 4, value);
}

static void vertex(int x, int y, int z)
{
    command(0x23, (unsigned short)x | (unsigned int)(unsigned short)y << 16);
    command(0x23, (unsigned short)z);
}

static void sized_quad(int size, int z, unsigned int attributes, unsigned int color)
{
    command(0x29, 0xc0 | attributes);
    command(0x20, color);
    command(0x40, 1);        /* quads */
    vertex(-size, -size, z);
    vertex( size, -size, z);
    vertex( size,  size, z);
    vertex(-size,  size, z);
    command(0x41, 0);
}

static void quad(int z, unsigned int attributes, unsigned int color)
{
    sized_quad(0x800, z, attributes, color);
}

static int check_depth(const char *name, int z, unsigned short clear,
                       unsigned int attributes, int expected)
{
    memset(io_regs, 0, sizeof io_regs);
    gpu3d_reset();
    IO32(0x350) = 31u << 16; /* opaque black */
    IO16(0x354) = clear;
    quad(z, (31u << 16) | attributes, 31);
    command(0x50, 0);        /* Z buffering */
    gpu3d_vblank();
    int visible = (gpu3d_color[96][128] & 63) != 0;
    printf("%s: %s\n", name, visible == expected ? "pass" : "FAIL");
    return visible != expected;
}

static int check_pixel(const char *name, int x, int y, unsigned int color, unsigned char alpha)
{
    int match = gpu3d_color[y][x] == color && gpu3d_alpha[y][x] == alpha;
    printf("%s: %s\n", name, match ? "pass" : "FAIL");
    return !match;
}

static int check_fog(void)
{
    memset(io_regs, 0, sizeof io_regs);
    gpu3d_reset();
    IO16(0x60) = (9u << 8) | 0x80;
    IO32(0x350) = (31u << 16) | 0x8000 | 31; /* fogged red, alpha 31 */
    IO16(0x354) = 2;                         /* Z=0x5ff, midpoint of the first two entries */
    IO32(0x358) = 31u << 10;                 /* blue fog, alpha 0 */
    IO8(0x361) = 127;

    quad(-0x1000, 31u << 16, 31u << 5);      /* unfogged green */
    command(0x50, 0);
    gpu3d_vblank();
    int failures = check_pixel("depth interpolates fog density", 0, 0, 31 | (31u << 12), 15);
    failures += check_pixel("unfogged foreground keeps its color", 128, 96, 63u << 6, 31);
    IO16(0x60) |= 0x40;
    gpu3d_vblank();                          /* no new geometry */
    failures += check_pixel("alpha-only fog updates at VBlank", 0, 0, 63, 15);
    IO8(0x360) = 127;
    gpu3d_vblank();
    failures += check_pixel("maximum fog density replaces alpha", 0, 0, 63, 0);

    IO16(0x60) &= ~0x40;                    /* RGB blending is also disabled */
    quad(-0x1000, 15u << 16, 31u << 5);
    command(0x50, 0);
    gpu3d_vblank();
    failures += check_pixel("unfogged translucent fragment clears fog and keeps larger alpha",
                            128, 96, 63u << 6, 31);
    return failures;
}

static int check_edges(void)
{
    memset(io_regs, 0, sizeof io_regs);
    gpu3d_reset();
    IO16(0x60) = 0x20;
    IO16(0x332) = 31u << 5;               /* green edge for polygon IDs 8..15 */
    IO32(0x350) = (63u << 24) | (31u << 16);
    IO16(0x354) = 0x7fff;
    quad(0, (8u << 24) | (31u << 16), 31); /* red */
    command(0x50, 0);
    gpu3d_vblank();
    int failures = check_pixel("edge uses the polygon's edge color", 64, 96, 63u << 6, 31);
    failures += check_pixel("interior and triangulation stay unmarked", 128, 96, 63, 31);
    failures += check_pixel("background stays unmarked", 63, 96, 0, 31);

    IO32(0x350) = (8u << 24) | (31u << 16);
    gpu3d_vblank();
    failures += check_pixel("same opaque ID suppresses the edge", 64, 96, 63, 31);
    return failures;
}

static int check_translucent_ids(void)
{
    memset(io_regs, 0, sizeof io_regs);
    gpu3d_reset();
    IO16(0x60) = 8;                        /* alpha blending */
    IO32(0x350) = 31u << 16;
    IO16(0x354) = 0x7fff;
    quad(0, (4u << 24) | (15u << 16), 31);
    quad(0, (4u << 24) | (15u << 16), 31);
    command(0x50, 0);
    gpu3d_vblank();
    int failures = check_pixel("repeated translucent ID only blends once", 128, 96, 31, 31);

    quad(0, (4u << 24) | (15u << 16), 31);
    quad(0, (5u << 24) | (15u << 16), 31);
    command(0x50, 0);
    gpu3d_vblank();
    failures += check_pixel("different translucent IDs blend separately", 128, 96, 47, 31);
    return failures;
}

static int check_shadows(void)
{
    memset(io_regs, 0, sizeof io_regs);
    gpu3d_reset();
    IO16(0x60) = 8;
    IO32(0x350) = (63u << 24) | (31u << 16);
    IO16(0x354) = 0x7fff;
    const unsigned int white = 0x7fff, opaque = 31u << 16, shadow = (15u << 16) | 0x30;
    const unsigned int white_rgb = 0x3ffff, half_white = 31 | (31u << 6) | (31u << 12);

    quad(0, (1u << 24) | opaque, white);
    sized_quad(0x400, 0x800, shadow, 0);  /* mask behind the receiver */
    quad(-0x800, (2u << 24) | shadow, 0);
    quad(-0x800, (2u << 24) | shadow, 0);
    command(0x50, 1);                    /* preserve the translucent submission order */
    gpu3d_vblank();
    int failures = check_pixel("shadow darkens the masked receiver once", 128, 96, half_white, 31);
    failures += check_pixel("shadow stays inside the mask", 80, 96, white_rgb, 31);

    quad(0, (1u << 24) | opaque, white);
    sized_quad(0x400, 0x800, shadow, 0);
    quad(-0x800, (1u << 24) | shadow, 0);
    command(0x50, 1);
    gpu3d_vblank();
    failures += check_pixel("shadow ID matching the receiver is skipped", 128, 96, white_rgb, 31);

    quad(0, (1u << 24) | opaque, white);
    sized_quad(0x400, -0x800, shadow, 0); /* the mask passes depth, so writes no stencil */
    quad(-0x800, (2u << 24) | shadow, 0);
    command(0x50, 1);
    gpu3d_vblank();
    failures += check_pixel("a mask in front never sets the stencil", 128, 96, white_rgb, 31);
    return failures;
}

static int check_antialias_layers(void)
{
    memset(io_regs, 0, sizeof io_regs);
    gpu3d_reset();
    IO16(0x60) = 0x30;                  /* anti-aliasing and edge color */
    IO16(0x332) = 31u << 5;             /* green edge */
    IO32(0x350) = (63u << 24) | (31u << 16) | (31u << 10);
    IO16(0x354) = 0x7fff;
    const unsigned int front = (8u << 24) | (31u << 16);
    const unsigned int back = (9u << 24) | (31u << 16);
    const unsigned int blue = 31u << 10;
    const unsigned int green_blue = (33u << 6) | (29u << 12);
    quad(0, front, 31);
    command(0x50, 0);
    gpu3d_vblank();
    int failures = check_pixel("AA weights edge color over opaque clear", 64, 96, green_blue, 31);
    IO32(0x350) &= ~(31u << 16);
    gpu3d_vblank();
    failures += check_pixel("AA keeps RGB over transparent clear", 64, 96, 63u << 6, 16);

    quad(0, front, 31);
    sized_quad(0xa00, 0x800, back, blue);
    command(0x50, 0);
    gpu3d_vblank();
    failures += check_pixel("later distant polygon can fill the lower layer", 64, 96, green_blue, 31);
    failures += check_pixel("distant polygon does not replace interior", 128, 96, 63, 31);

    IO16(0x60) = 0xb0;
    IO32(0x358) = (31u << 16) | 31;
    for (int i = 0; i < 32; i++) IO8(0x360 + i) = 127;
    quad(0, front, 31);
    sized_quad(0xa00, 0x800, back | 0x8000, blue);
    command(0x50, 0);
    gpu3d_vblank();
    failures += check_pixel("lower layer is fogged before AA", 64, 96, 29 | (33u << 6), 31);

    IO16(0x60) = 0x38;
    quad(0, front, 31);
    sized_quad(0xa00, 0x800, back, blue);
    sized_quad(0xa00, 0, (15u << 16) | (1u << 14) | 0x30, 0);
    sized_quad(0xa00, -0x800, (2u << 24) | (15u << 16) | 0x30, 0);
    command(0x50, 1);
    gpu3d_vblank();
    failures += check_pixel("stencil can shadow only the lower layer", 64, 96, (33u << 6) | (14u << 12), 31);
    return failures;
}

static void antialias_trapezoid(int lower_left)
{
    command(0x29, (8u << 24) | (31u << 16) | 0xc0);
    command(0x20, 31);
    command(0x40, 1);
    vertex(-0x800, 0x800, 0);
    vertex(0x800, 0x800, 0);
    vertex(0x800, -0x800, 0);
    vertex(lower_left, -0x800, 0);
    command(0x41, 0);
    command(0x50, 0);
    gpu3d_vblank();
}

static int check_antialias_coverage(void)
{
    memset(io_regs, 0, sizeof io_regs);
    gpu3d_reset();
    IO16(0x60) = 0x10;
    IO32(0x350) = (63u << 24) | (31u << 16) | (31u << 10);
    IO16(0x354) = 0x7fff;
    antialias_trapezoid(0x400); /* screen left edge runs from (64,48) to (160,144) */
    int failures = check_pixel("45-degree edge covers half a pixel", 96, 80, 31 | (31u << 12), 31);
    failures += check_pixel("fully covered pixels keep their color", 128, 80, 63, 31);
    failures += check_pixel("pixel outside the polygon keeps the clear color", 95, 80, 63u << 12, 31);

    antialias_trapezoid(-0x200); /* left edge runs from (64,48) to (112,144) */
    failures += check_pixel("AA keeps three-quarter coverage", 80, 80, 47 | (15u << 12), 31);
    failures += check_pixel("AA draws coverage outside the pixel center", 80, 81, 15 | (47u << 12), 31);
    return failures;
}

static void draw_fractional_viewport_quad(void)
{
    command(0x29, (31u << 16) | 0xc0);
    command(0x20, 31);
    command(0x40, 1);
    vertex(-0x800, -0x800, 0);
    vertex(24, -0x800, 0);
    vertex(24, 0x7e0, 0);
    vertex(-0x800, 0x7e0, 0);
    command(0x41, 0);
}

#ifdef GPU3D_TEST_METAL
static int read_render_pixels(SDL_GPUDevice *device, unsigned int wide_scale, unsigned int x, unsigned int y,
                              Uint32 *result, size_t count)
{
    const unsigned int scale = RASTER_MAX_SCALE;
    unsigned int width = wide_scale ? raster_wide_width(wide_scale) : RASTER_WIDTH * scale;
    unsigned int height = RASTER_HEIGHT * (wide_scale ? wide_scale : scale);
    if ((wide_scale ? raster_metal_stage_wide() : raster_metal_stage(scale)) != 1)
        return 0;

    const SDL_GPUTransferBufferCreateInfo info = {
        .usage = SDL_GPU_TRANSFERBUFFERUSAGE_DOWNLOAD, .size = width * height * sizeof(Uint32),
    };
    SDL_GPUTransferBuffer *readback = SDL_CreateGPUTransferBuffer(device, &info);
    if (!readback)
        return 0;
    int passed = 0;
    SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(device);
    if (cmd) {
        MetalRasterDraws draws = {0};
        SDL_GPUTexture *texture = wide_scale ? raster_metal_draw_wide(cmd, &draws) :
            raster_metal_draw(cmd, scale, &draws);
        const SDL_GPUTextureRegion source = {.texture = texture, .w = width, .h = height, .d = 1};
        const SDL_GPUTextureTransferInfo target = {.transfer_buffer = readback};
        SDL_GPUCopyPass *copy = SDL_BeginGPUCopyPass(cmd);
        SDL_DownloadFromGPUTexture(copy, &source, &target);
        SDL_EndGPUCopyPass(copy);
        SDL_GPUFence *fence = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd);
        if (fence)
            raster_metal_submitted(&draws);
        if (fence && SDL_WaitForGPUFences(device, true, &fence, 1)) {
            const Uint32 *pixels = SDL_MapGPUTransferBuffer(device, readback, false);
            if (pixels) {
                memcpy(result, pixels + y * width + x, count * sizeof *result);
                passed = 1;
                SDL_UnmapGPUTransferBuffer(device, readback);
            }
        }
        if (fence)
            SDL_ReleaseGPUFence(device, fence);
    }
    SDL_ReleaseGPUTransferBuffer(device, readback);
    return passed;
}

static int check_raster_cache(SDL_GPUDevice *device)
{
    const unsigned int scale = RASTER_MAX_SCALE;
    memset(io_regs, 0, sizeof io_regs);
    gpu3d_reset();
    IO16(0x354) = 0x7fff;
    quad(0, 31u << 16, 31);
    command(0x50, 0);
    gpu3d_vblank();
    if (raster_metal_stage(scale) != 1)
        return 1;
    unsigned int serial = gpu3d_raster_input()->serial;

    SDL_GPUCommandBuffer *cmd = SDL_AcquireGPUCommandBuffer(device);
    if (!cmd)
        return 1;
    MetalRasterDraws canceled = {0};
    raster_metal_draw(cmd, scale, &canceled);
    if (!SDL_CancelGPUCommandBuffer(cmd))
        return 1;

    cmd = SDL_AcquireGPUCommandBuffer(device);
    if (!cmd)
        return 1;
    MetalRasterDraws retry = {0};
    raster_metal_draw(cmd, scale, &retry);
    if (!SDL_SubmitGPUCommandBuffer(cmd))
        return 1;
    raster_metal_submitted(&retry);

    cmd = SDL_AcquireGPUCommandBuffer(device);
    if (!cmd)
        return 1;
    MetalRasterDraws held = {0};
    raster_metal_draw(cmd, scale, &held);
    if (!SDL_SubmitGPUCommandBuffer(cmd))
        return 1;
    raster_metal_submitted(&held);

    Uint32 red, green;
    int passed = canceled.ds[scale - 1] == serial && retry.ds[scale - 1] == serial &&
        held.ds[scale - 1] == 0 && read_render_pixels(device, 0, 128 * scale, 96 * scale, &red, 1) &&
        (red & 0x3ffff) == 63;
    gpu3d_reset();
    quad(0, 31u << 16, 31u << 5);
    command(0x50, 0);
    gpu3d_vblank();
    passed = passed && read_render_pixels(device, 0, 128 * scale, 96 * scale, &green, 1) &&
        (green & 0x3ffff) == (63u << 6);
    printf("Metal reuses submitted geometry, retries cancellation, and redraws after reset: %s\n",
           passed ? "pass" : "FAIL");
    return !passed;
}

static int check_scaled_raster(SDL_GPUDevice *device)
{
    const unsigned int scale = RASTER_MAX_SCALE;
    memset(io_regs, 0, sizeof io_regs);
    gpu3d_reset();
    IO16(0x60) = 0x10;
    IO32(0x350) = (63u << 24) | (31u << 16) | (31u << 10);
    IO16(0x354) = 0x7fff;
    antialias_trapezoid(0x400);

    /* Both samples occupy DS pixel (96,80) on the diagonal edge. */
    Uint32 pixels[RASTER_MAX_SCALE];
    int passed = read_render_pixels(device, 0, 96 * scale, 80 * scale, pixels, RASTER_MAX_SCALE) &&
        (pixels[0] & 0x3ffff) != 63 && (pixels[scale - 1] & 0x3ffff) == 63;
    printf("Metal %ux render resolves distinct samples inside one DS pixel: %s\n", scale, passed ? "pass" : "FAIL");
    return !passed;
}

static int check_metal_edge_switch(SDL_GPUDevice *device)
{
    const unsigned int scale = RASTER_MAX_SCALE;
    memset(io_regs, 0, sizeof io_regs);
    gpu3d_reset();
    IO16(0x332) = 31u << 5;
    IO32(0x350) = (63u << 24) | (31u << 16);
    IO16(0x354) = 0x7fff;
    quad(0, (8u << 24) | (31u << 16), 31);
    command(0x50, 0);

    Uint32 pixel;
    gpu3d_vblank();
    int passed = read_render_pixels(device, 0, 64 * scale, 96 * scale, &pixel, 1) &&
        (pixel & 0x3ffff) == 63;
    IO16(0x60) = RASTER_EDGE_MARKING;
    gpu3d_vblank();
    passed = passed && read_render_pixels(device, 0, 64 * scale, 96 * scale, &pixel, 1) &&
        (pixel & 0x3ffff) == (63u << 6);
    IO16(0x60) = 0;
    gpu3d_vblank();
    passed = passed && read_render_pixels(device, 0, 64 * scale, 96 * scale, &pixel, 1) &&
        (pixel & 0x3ffff) == 63;
    printf("Metal updates edge marking on a held scene: %s\n", passed ? "pass" : "FAIL");
    return !passed;
}

static int check_scaled_texture(SDL_GPUDevice *device, const char *name, unsigned int param,
                                unsigned int st, Uint32 expected_color)
{
    memset(io_regs, 0, sizeof io_regs);
    gpu3d_reset();
    IO16(0x60) = 1;
    IO16(0x354) = 0x7fff;
    textures_mapped = 1;
    texture[0] = 1;
    texture[1] = 2;
    texture[7] = 2;
    texture[8] = 3;
    texture[9] = 4;
    static const unsigned char colors[] = {0x1f, 0x00, 0xe0, 0x03, 0x00, 0x7c, 0xff, 0x7f};
    memcpy(palette + 2, colors, sizeof colors);
    static const unsigned char direct_row0[] = {0x1f, 0x80, 0xe0, 0x03};
    static const unsigned char direct_row1[] = {0x00, 0xfc, 0xff, 0xff};
    memcpy(texture + 64, direct_row0, sizeof direct_row0); /* Opaque red, transparent green. */
    memcpy(texture + 80, direct_row1, sizeof direct_row1); /* Opaque blue and white. */
    texture[128] = 1;
    texture[129] = 0;
    texture[136] = 3;
    texture[137] = 4;
    command(0x2a, param);
    command(0x22, st);
    quad(0, 31u << 16, 0x7fff);
    command(0x50, 0);
    gpu3d_vblank();
    textures_mapped = 0;

    Uint32 expected = (31u << 18) | expected_color;
    Uint32 pixel = 0;
    int passed = read_render_pixels(device, 0, 128 * RASTER_MAX_SCALE, 96 * RASTER_MAX_SCALE, &pixel, 1) &&
        (pixel & 0x7fffff) == expected;
    printf("Metal scaled texture %s: %s (got 0x%06x, expected 0x%06x)\n",
           name, passed ? "pass" : "FAIL", pixel & 0x7fffff, expected);
    return !passed;
}

static void draw_texture_strip(int right_x, unsigned int left_s, unsigned int right_s)
{
    command(0x29, (31u << 16) | 0xc0);
    command(0x20, 0x7fff);
    command(0x40, 1);
    command(0x22, left_s | (8u << 16));
    vertex(-0x800, -0x800, 0);
    command(0x22, right_s | (8u << 16));
    vertex(right_x, -0x800, 0);
    vertex(right_x, 0x800, 0);
    command(0x22, left_s | (8u << 16));
    vertex(-0x800, 0x800, 0);
    command(0x41, 0);
    command(0x50, 0);
    gpu3d_vblank();
}

static int check_atlas_texture(SDL_GPUDevice *device)
{
    memset(io_regs, 0, sizeof io_regs);
    gpu3d_reset();
    IO16(0x60) = 1;
    IO16(0x354) = 0x7fff;
    textures_mapped = 1;
    texture[0] = 1;
    texture[1] = 2;
    texture[2] = 3;
    static const unsigned char colors[] = {0x1f, 0x00, 0xe0, 0x03, 0x00, 0x7c};
    memcpy(palette + 2, colors, sizeof colors);
    command(0x2a, 4u << 26);
    draw_texture_strip(0x800, 16, 32); /* The quad uses only texel (1, 0). */
    textures_mapped = 0;

    Uint32 row[128 * RASTER_MAX_SCALE];
    int passed = read_render_pixels(device, 0, 64 * RASTER_MAX_SCALE, 96 * RASTER_MAX_SCALE,
                                    row, sizeof row / sizeof *row);
    for (size_t i = 0; passed && i < sizeof row / sizeof *row; i++)
        passed = (row[i] & 0x7fffff) == ((31u << 18) | (63u << 6));
    printf("Metal scaled texture stays inside the atlas region: %s\n", passed ? "pass" : "FAIL");
    return !passed;
}

static int check_centered_texture_samples(SDL_GPUDevice *device)
{
    memset(io_regs, 0, sizeof io_regs);
    gpu3d_reset();
    IO16(0x60) = 1;
    IO16(0x354) = 0x7fff;
    textures_mapped = 1;
    texture[0] = 1;
    texture[1] = 2;
    static const unsigned char colors[] = {0x1f, 0x00, 0xe0, 0x03};
    memcpy(palette + 2, colors, sizeof colors);
    command(0x2a, 4u << 26);
    draw_texture_strip(-0x700, 0, 8 * 16); /* One texel per DS pixel. */
    textures_mapped = 0;

    const unsigned int scale = RASTER_MAX_SCALE;
    Uint32 pixel;
    /* The first sample inside DS pixel 65 is at texture S=1.125. */
    int passed = read_render_pixels(device, 0, 65 * scale, 96 * scale, &pixel, 1) &&
        (pixel & 0x3ffff) == (24 | (39u << 6));
    printf("Metal %ux rectangle samples texture at the pixel center: %s\n", scale, passed ? "pass" : "FAIL");
    return !passed;
}

static int check_minified_texture(SDL_GPUDevice *device, int cutout, int triangle)
{
    memset(io_regs, 0, sizeof io_regs);
    gpu3d_reset();
    IO16(0x60) = 1;
    IO16(0x354) = 0x7fff;
    textures_mapped = 1;
    for (unsigned int i = 0; i < 64; i++)
        texture[i] = (i & 1) ? 2 : 1;
    if (cutout)
        texture[0] = 0;
    static const unsigned char colors[] = {0x1f, 0x00, 0xe0, 0x03};
    memcpy(palette + 2, colors, sizeof colors);
    command(0x2a, (4u << 26) | (cutout ? 1u << 29 : 0));
    /* Eight texels across one DS pixel, offset by half a texel. */
    if (triangle) {
        command(0x29, (31u << 16) | 0xc0);
        command(0x20, 0x7fff);
        command(0x40, 0);
        command(0x22, 8 | (8u << 16));
        vertex(-0x800, -0x800, 0);
        command(0x22, 136 | (8u << 16));
        vertex(-0x7e0, -0x800, 0);
        command(0x22, 8 | (8u << 16));
        vertex(-0x800, 0x800, 0);
        command(0x41, 0);
        command(0x50, 0);
        gpu3d_vblank();
    } else {
        draw_texture_strip(-0x7e0, 8, 136);
    }
    textures_mapped = 0;

    const unsigned int scale = RASTER_MAX_SCALE;
    Uint32 pixel = 0;
    Uint32 expected = (31u << 18) | (cutout ? 63u << 6 : 32u | (32u << 6));
    int passed = read_render_pixels(device, 0, 64 * scale, 96 * scale, &pixel, 1) &&
        (pixel & 0x7fffff) == expected;
    printf("Metal minified %s: %s (got 0x%06x, expected 0x%06x)\n",
           cutout ? "cutout keeps the central texel" : triangle ? "triangle averages stripes" : "rectangle averages stripes",
           passed ? "pass" : "FAIL", pixel & 0x7fffff, expected);
    return !passed;
}

static int check_minified_both_axes(SDL_GPUDevice *device)
{
    memset(io_regs, 0, sizeof io_regs);
    gpu3d_reset();
    IO16(0x60) = 1;
    IO16(0x354) = 0x7fff;
    textures_mapped = 1;
    for (unsigned int y = 0; y < 8; y++)
        for (unsigned int x = 0; x < 8; x++)
            texture[y * 8 + x] = 1 + (x & 1) + 2 * (y & 1);
    static const unsigned char colors[] = {0, 0, 0x1f, 0, 0xe0, 3, 0xff, 3};
    memcpy(palette + 2, colors, sizeof colors);
    command(0x2a, 4u << 26);
    command(0x29, (31u << 16) | 0xc0);
    command(0x20, 0x7fff);
    command(0x40, 1);
    command(0x22, 8 | (136u << 16));
    vertex(-0x800, 0x7d5, 0);
    command(0x22, 136 | (136u << 16));
    vertex(-0x7e0, 0x7d5, 0);
    command(0x22, 136 | (8u << 16));
    vertex(-0x7e0, 0x800, 0);
    command(0x22, 8 | (8u << 16));
    vertex(-0x800, 0x800, 0);
    command(0x41, 0);
    command(0x50, 0);
    gpu3d_vblank();
    textures_mapped = 0;

    /* Eight texels fit in one DS pixel in both directions. */
    const unsigned int scale = RASTER_MAX_SCALE;
    Uint32 pixel = 0;
    int passed = read_render_pixels(device, 0, 64 * scale, 48 * scale, &pixel, 1) &&
        (pixel & 0x7fffff) == (32 | (32u << 6) | (31u << 18));
    printf("Metal minification averages the footprint in both directions: %s\n", passed ? "pass" : "FAIL");
    return !passed;
}

static int check_wide_subpixel(SDL_GPUDevice *device)
{
    memset(io_regs, 0, sizeof io_regs);
    gpu3d_reset();
    IO32(0x350) = 31u << 16;
    IO16(0x354) = 0x7fff;
    battle_wide_enable(1);
    BattleGeometry previous = battle_wide_set_scope(BATTLE_WORLD);
    draw_fractional_viewport_quad();
    battle_wide_set_scope(previous);
    command(0x50, 0);
    gpu3d_vblank();

    /* The top edge is at 48.75 DS rows. Sample on each side at 3x. */
    Uint32 before_top, after_top, right[2];
    int passed = read_render_pixels(device, RASTER_WIDE_SCALE, 400, 145, &before_top, 1) &&
        read_render_pixels(device, RASTER_WIDE_SCALE, 400, 146, &after_top, 1) &&
        read_render_pixels(device, RASTER_WIDE_SCALE, 513, 288, right, 2) &&
        (before_top & 0x3ffff) == 0 && (after_top & 0x3ffff) == 63 &&
        (right[0] & 0x3ffff) == 63 && (right[1] & 0x3ffff) == 0;
    battle_wide_enable(0);
    printf("Metal widescreen resolves fractional viewport edges: %s\n", passed ? "pass" : "FAIL");
    return !passed;
}

static int check_scaled_viewport(SDL_GPUDevice *device)
{
    memset(io_regs, 0, sizeof io_regs);
    gpu3d_reset();
    IO16(0x60) = 1;
    IO32(0x350) = 31u << 16;
    IO16(0x354) = 0x7fff;
    textures_mapped = 1;
    memset(texture, 1, 64);
    palette[2] = 31;
    palette[3] = 0;
    command(0x2a, 4u << 26);
    command(0x22, 0);
    draw_fractional_viewport_quad();
    command(0x50, 0);
    gpu3d_vblank();
    /* The scaled snapshot must use the palette captured before this write. */
    palette[2] = 0xe0;
    palette[3] = 3;
    textures_mapped = 0;

    /* Right edge at 128.75 and top at 48.75, in DS coordinates. */
    Uint32 right[4], above, below;
    int passed = read_render_pixels(device, 0, 512, 384, right, 4) &&
        read_render_pixels(device, 0, 400, 194, &above, 1) &&
        read_render_pixels(device, 0, 400, 195, &below, 1) &&
        (right[0] & 0x3ffff) == 63 && (right[1] & 0x3ffff) == 63 &&
        (right[2] & 0x3ffff) == 63 && (right[3] & 0x3ffff) == 0 &&
        (above & 0x3ffff) == 0 && (below & 0x3ffff) == 63 &&
        gpu3d_color[96][128] == 0 && gpu3d_color[48][100] == 63;
    printf("Metal 4x DS viewport resolves fractional edges: %s\n", passed ? "pass" : "FAIL");
    return !passed;
}

static int check_wide_scales(SDL_GPUDevice *device)
{
    static const unsigned int widths[] = {342, 682, 1024, 1366};
    int failures = 0;
    for (unsigned int scale = 1; scale <= RASTER_MAX_SCALE; scale++) {
        raster_metal_close();
        if (raster_metal_open(device, 1, scale) != 0)
            return failures + 1;
        memset(io_regs, 0, sizeof io_regs);
        gpu3d_reset();
        IO16(0x354) = 0x7fff;
        battle_wide_enable(1);
        BattleGeometry previous = battle_wide_set_scope(BATTLE_WORLD);
        sized_quad(0x2000, 0, (9u << 24) | (31u << 16), 31);
        battle_wide_set_scope(previous);
        command(0x50, 0);
        gpu3d_vblank();
        unsigned int width = raster_wide_width(scale);
        unsigned int row = RASTER_HEIGHT * scale - 1;
        Uint32 left, right;
        Uint32 expected = 63 | (31u << 18) | (9u << 23);
        int passed = width == widths[scale - 1] &&
            read_render_pixels(device, scale, 0, row, &left, 1) &&
            read_render_pixels(device, scale, width - 1, row, &right, 1) &&
            left == expected && right == expected;
        battle_wide_enable(0);
        printf("Metal %ux widescreen fills %ux%u and keeps polygon IDs: %s\n",
               scale, width, row + 1, passed ? "pass" : "FAIL");
        failures += !passed;
    }
    return failures;
}
#endif

static int check_clipped_gradient(void)
{
    memset(io_regs, 0, sizeof io_regs);
    gpu3d_reset();
    IO32(0x350) = 31u << 16;
    IO16(0x354) = 0x7fff;
    command(0x29, (31u << 16) | 0xc0);
    command(0x40, 1);
    command(0x20, 4);
    vertex(-0x800, -0x800, 0);
    vertex(0x800, -0x800, 0);
    command(0x20, 13);
    vertex(0x800, 0x1800, 0);
    vertex(-0x800, 0x1800, 0);
    command(0x41, 0);
    command(0x50, 0);
    gpu3d_vblank();
    int failures = check_pixel("clipped gradient top rounds in RGB5", 100, 0, 23, 31);
    failures += check_pixel("gradient keeps precision through shading", 100, 36, 20, 31);
    failures += check_pixel("gradient midpoint keeps precision", 100, 72, 16, 31);
    failures += check_pixel("unclipped edge keeps its original red", 100, 143, 9, 31);
    return failures;
}

static int check_viewport_quantization(void)
{
    memset(io_regs, 0, sizeof io_regs);
    gpu3d_reset();
    IO32(0x350) = 31u << 16;
    IO16(0x354) = 0x7fff;
    draw_fractional_viewport_quad();
    command(0x50, 0);
    gpu3d_vblank();
    int failures = check_pixel("viewport includes the last pixel inside a vertical edge", 127, 96, 63, 31);
    failures += check_pixel("viewport truncates X=128.75 to a right edge at 128", 128, 96, 0, 31);
    failures += check_pixel("viewport truncates Y before scanline coverage", 100, 48, 63, 31);
    return failures;
}

static void textured_vertex(int x, int y, int t)
{
    command(0x22, (unsigned int)t << 16);
    vertex(x, y, 0);
}

static int check_rect_texture(void)
{
    memset(io_regs, 0, sizeof io_regs);
    gpu3d_reset();
    IO16(0x60) = 1;
    IO32(0x350) = 31u << 16;
    IO16(0x354) = 0x7fff;
    textures_mapped = 1;
    texture[111 * 8] = 1;
    texture[112 * 8] = 2;
    palette[2] = 31;
    palette[4] = 0xe0;
    palette[5] = 3;
    command(0x29, (31u << 16) | 0xc0);
    command(0x2a, (4u << 26) | (5u << 23));
    command(0x20, 0x7fff);
    command(0x40, 1);
    /* This wall's top T starts partway into a tile after clipping. */
    textured_vertex(1664, 4096, 1503);
    textured_vertex(2176, 4096, 1503);
    textured_vertex(2176, 2304, 2176);
    textured_vertex(1664, 2304, 2176);
    command(0x41, 0);
    command(0x50, 0);
    gpu3d_vblank();
    textures_mapped = 0;
    int failures = check_pixel("clipped wall samples texture row 111 at y=18", 181, 18, 63, 31);
    failures += check_pixel("clipped wall samples texture row 112 at y=19", 181, 19, 63u << 6, 31);
    return failures;
}

static int check_compressed_palette(void)
{
    memset(io_regs, 0, sizeof io_regs);
    gpu3d_reset();
    IO16(0x60) = 1;
    IO32(0x350) = 31u << 16;
    IO16(0x354) = 0x7fff;
    textures_mapped = 1;
    texture[0] = 0;      /* texel index 0 in the first block */
    texture_info[0] = 1; /* mode 0, palette four bytes past base */
    palette[4] = 31;
    palette[5] = 0;
    palette[8] = 0xe0;
    palette[9] = 3;
    command(0x2a, 5u << 26);
    command(0x2b, 0);
    command(0x22, 0);
    quad(0, 31u << 16, 0x7fff);
    command(0x50, 0);
    gpu3d_vblank();
    textures_mapped = 0;
    return check_pixel("compressed palette offset is in four-byte units", 128, 96, 63, 31);
}

static void outside_quad(unsigned int id)
{
    command(0x29, (id << 24) | (31u << 16) | 0xc0);
    command(0x20, 31);
    command(0x40, 1);
    vertex(0x1100, -0x800, 0);
    vertex(0x1300, -0x800, 0);
    vertex(0x1300, 0x800, 0);
    vertex(0x1100, 0x800, 0);
    command(0x41, 0);
}

static int check_widescreen(void)
{
    memset(io_regs, 0, sizeof io_regs);
    gpu3d_reset();
    IO32(0x350) = 31u << 16;
    IO16(0x354) = 0x7fff;
    gpu3d_record_raster(1);
    battle_wide_enable(1);
    outside_quad(1); /* HUD keeps the DS crop. */
    battle_wide_set_scope(BATTLE_WORLD);
    battle_wide_tag_command(0x02004000);
    battle_wide_set_scope(BATTLE_HUD);
    BattleGeometry prior = battle_wide_dma_begin(0x02004000);
    outside_quad(2); /* Deferred world geometry crosses the DS edge. */
    battle_wide_set_scope(prior);
    command(0x50, 0);
    gpu3d_vblank();
    const RasterInput *wide = gpu3d_wide_input();
    int passed = wide && wide->outside == 1 &&
        (wide->scene.primitives[0].polygon.attr >> 24 & 63) == 2 &&
        gpu3d_color[96][255] == 0;
    battle_wide_enable(0);
    printf("world clip widens while HUD and CPU capture keep the DS crop: %s\n", passed ? "pass" : "FAIL");
    return !passed;
}

static int check_raster_serials(void)
{
    memset(io_regs, 0, sizeof io_regs);
    gpu3d_reset();
    gpu3d_record_raster(1);
    IO16(0x354) = 0x7fff;
    quad(0, 31u << 16, 31);
    command(0x50, 0);
    gpu3d_vblank();
    unsigned int first = gpu3d_raster_input()->serial;

    gpu3d_vblank();
    int held = gpu3d_raster_input()->serial == first;

    gpu3d_reset();
    int empty = gpu3d_raster_input() == NULL;
    quad(0, 31u << 16, 31u << 5);
    command(0x50, 0);
    gpu3d_vblank();
    unsigned int second = gpu3d_raster_input()->serial;
    int passed = held && empty && first && second && first != second;
    printf("Raster serial stays stable on a held frame and changes across reset: %s\n",
           passed ? "pass" : "FAIL");
    return !passed;
}

int main(void)
{
#ifdef GPU3D_TEST_METAL
    if (!SDL_Init(SDL_INIT_VIDEO))
        return 2;
    SDL_GPUDevice *device = SDL_CreateGPUDevice(SDL_GPU_SHADERFORMAT_MSL, false, "metal");
    if (!device || raster_metal_open(device, RASTER_MAX_SCALE, RASTER_WIDE_SCALE) != 0)
        return 2;
#endif
    int failures = 0;
    failures += check_depth("far plane versus maximum clear depth", 0x1000, 0x7fff, 0, 1);
    failures += check_depth("far plane versus nearer clear depth", 0x1000, 0x7ffe, 0, 0);
    failures += check_depth("near plane versus minimum clear depth", -0x1000, 0, 0, 1);
    failures += check_depth("within equal-depth range", 0, 0x3fff, 1u << 14, 1);
    failures += check_depth("outside equal-depth range", 0, 0x4000, 1u << 14, 0);
    failures += check_fog();
    failures += check_edges();
    failures += check_translucent_ids();
    failures += check_shadows();
    failures += check_antialias_layers();
    failures += check_antialias_coverage();
    failures += check_clipped_gradient();
    failures += check_viewport_quantization();
    failures += check_rect_texture();
    failures += check_compressed_palette();
    failures += check_widescreen();
    failures += check_raster_serials();
#ifdef GPU3D_TEST_METAL
    int scaled_failures = check_scaled_raster(device);
    scaled_failures += check_metal_edge_switch(device);
    scaled_failures += check_raster_cache(device);
    /* Sample (0.875, 0.875) between texel centers at 0.5 and 1.5. */
    unsigned int interior = 14 | (14u << 16);
    scaled_failures += check_scaled_texture(device, "blends four opaque texels", 4u << 26,
                                            interior, 33 | 24u << 6 | 24u << 12);
    scaled_failures += check_scaled_texture(device, "smooths opaque texels inside an indexed cutout",
                                            (4u << 26) | (1u << 29), interior, 33 | 24u << 6 | 24u << 12);
    scaled_failures += check_scaled_texture(device, "keeps indexed cutout edges sharp", (4u << 26) | (1u << 29) | 16,
                                            interior, 63);
    scaled_failures += check_scaled_texture(device, "avoids transparent neighbors", (7u << 26) | 8,
                                            interior, 63);
    /* Sample (-0.25, 0.5) across the left texture boundary. */
    unsigned int boundary = 0xfffc | (8u << 16);
    scaled_failures += check_scaled_texture(device, "clamps at the edge", 4u << 26, boundary, 63);
    scaled_failures += check_scaled_texture(device, "blends across a repeat seam", (4u << 26) | 0x10000,
                                            boundary, 16 | 47u << 6);
    scaled_failures += check_scaled_texture(device, "mirrors at the edge", (4u << 26) | 0x50000,
                                            boundary, 63);
    scaled_failures += check_atlas_texture(device);
    scaled_failures += check_centered_texture_samples(device);
    scaled_failures += check_minified_texture(device, 0, 0);
    scaled_failures += check_minified_texture(device, 0, 1);
    scaled_failures += check_minified_texture(device, 1, 0);
    scaled_failures += check_minified_both_axes(device);
    scaled_failures += check_wide_subpixel(device);
    scaled_failures += check_scaled_viewport(device);
    scaled_failures += check_wide_scales(device);
    metal_failures += scaled_failures;
    failures += metal_failures;
    printf("Metal raster checks: %s\n", metal_failures ? "FAIL" : "pass");
    raster_metal_close();
    SDL_DestroyGPUDevice(device);
    SDL_Quit();
#endif
    return failures != 0;
}
