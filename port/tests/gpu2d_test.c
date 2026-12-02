/* Exercise BG and OBJ mosaic through the line renderer and the mapped VRAM banks. */
#include <stdio.h>
#include <string.h>

#include "gpu2d.h"
#include "gpu3d.h"
#include "io.h"
#include "vram.h"
#include "window.h"

unsigned char io_regs[IO_SIZE] __attribute__((aligned(4)));
static int failures;

static void pixel(const char *name, int x, int y, unsigned int expected)
{
    unsigned int actual = gpu2d_frame[0][y][x];
    unsigned int composed = compose_display(gpu2d_compose_frame.scanlines[0][y], gpu2d_compose_frame.pixels[0][y][x]);
    printf("%s: %s (%u, expected %u)\n", name, actual == expected ? "pass" : "FAIL", actual, expected);
    failures += actual != expected;
    if (composed != actual) {
        printf("%s: latched composition %u, expected drawn pixel %u\n", name, composed, actual);
        failures++;
    }
}

static void text_mosaic(void)
{
    IO32(0) = (1u << 16) | (1u << 8);
    IO16(0x08) = 0x01c0; /* BG0 8bpp, mosaic, map at 0x800 */
    IO16(0x10) = IO16(0x12) = 1;
    IO16(0x4c) = 0x21;  /* 2 pixels wide, 3 lines high */
    gpu2d_reset();
    gpu2d_line(0);
    pixel("text first horizontal block", 1, 0, 20);
    pixel("text next horizontal block", 2, 0, 24);
    IO16(0x4c) = 0x02;  /* horizontal change is live, vertical waits for the next block */
    gpu2d_line(1);
    pixel("text live width and latched height", 2, 1, 20);
    gpu2d_line(2);
    pixel("text last scanline of old height", 2, 2, 20);
    gpu2d_line(3);
    pixel("text new height sampled", 2, 3, 4);
    gpu2d_line(4);
    pixel("text one-line group", 2, 4, 20);

    unsigned char *tile = window_host(0x06000000, 64);
    tile[9] = 0;
    gpu2d_line(0);
    pixel("transparent text sample", 2, 0, 0);
    tile[9] = 10;
}

static void affine_mosaic(void)
{
    IO32(0) = (1u << 16) | (1u << 10) | 2;
    IO16(0x0c) = 0x0140; /* affine BG2 with mosaic */
    IO16(0x20) = IO16(0x24) = IO16(0x26) = 0x100;
    IO16(0x22) = 0x80;
    IO32(0x28) = IO32(0x2c) = 0x100;
    IO16(0x4c) = 0x12;   /* 3 pixels wide, 2 lines high */
    gpu2d_reset();
    gpu2d_line(0);
    gpu2d_line(1);
    pixel("affine uses the block's source coordinates", 2, 1, 20);
    gpu2d_line(2);
    pixel("affine steps to the next vertical block", 2, 2, 54);
}

static void obj_mosaic(void)
{
    IO8(0x241) = 0x82;     /* VRAM B mapped as engine A OBJ */
    vram_control_written();
    unsigned short *oam = window_host(0x07000000, 0x400);
    unsigned char *tile = window_host(0x06400000, 128);
    unsigned short *palette = window_host(0x05000200, 14);
    for (int i = 0; i < 128; i++)
        oam[i * 4] = 0x200; /* disable every OBJ */
    for (int i = 1; i <= 6; i++)
        palette[i] = (unsigned short)i;
    tile[0] = 1;
    tile[3] = 2;
    tile[4] = 3;
    tile[8] = tile[9] = 4;
    tile[16] = 5;
    tile[64] = 6;
    oam[0] = 0x3000;       /* 256 colors, mosaic */
    oam[1] = 1;            /* screen x=1, inside the first three-pixel block */
    oam[2] = 0x400;        /* priority 1 */
    IO32(0) = (1u << 16) | (1u << 12) | (1u << 4);
    IO16(0x4c) = 0x1200;   /* 3 pixels wide, 2 lines high */
    gpu2d_reset();
    gpu2d_line(0);
    pixel("OBJ coverage starts at its left edge", 0, 0, 0);
    pixel("OBJ block copies across transparent coverage", 2, 0, 2);
    pixel("transparent OBJ sample covers its whole block", 4, 0, 0);
    gpu2d_line(1);
    pixel("OBJ second line samples the first", 1, 1, 2);
    gpu2d_line(2);
    pixel("OBJ next vertical block", 1, 2, 10);

    oam[4] = 0x2000;       /* non-mosaic OBJ at higher priority */
    oam[5] = 4;
    oam[6] = 2;
    gpu2d_line(0);
    pixel("non-mosaic OBJ interrupts the block", 4, 0, 12);
    pixel("mosaic resumes at the next covered fragment", 5, 0, 6);

    oam[4] = 0x200;
    oam[0] = 0x3800;       /* same mosaic OBJ, now an OBJ window */
    IO32(0) |= (1u << 15) | (1u << 8);
    IO16(0x08) = 0x0180;
    IO16(0x10) = IO16(0x12) = 0;
    IO16(0x4a) = 0x0100;   /* show BG0 inside the OBJ window */
    gpu2d_line(0);
    pixel("OBJ window enabled at its opaque texel", 1, 0, 4);
    pixel("OBJ window ignores horizontal mosaic", 2, 0, 0);
    gpu2d_line(1);
    pixel("OBJ window ignores vertical mosaic", 2, 1, 22);
}

static void lcdc_capture(void)
{
    unsigned short *palette = window_host(0x05000000, 4);
    palette[1] = 0x03e0;
    IO8(0x242) = IO8(0x243) = 0x80;
    vram_control_written();
    unsigned short *source = (unsigned short *)vram_bank(VRAM_C);
    unsigned short *destination = (unsigned short *)vram_bank(VRAM_D);
    source[0] = 0x801f;
    source[0x4000] = 0xfc00;
    IO32(0) = (2u << 18) | (2u << 16) | (1u << 8);
    IO16(0x08) = 0x0180;
    IO16(0x6c) = 0x4010; /* brighten the display to white */
    IO32(0x64) = 0x80030000;
    gpu2d_reset();
    gpu2d_line(0);
    pixel("master brightness applies to LCDC display", 0, 0, 0x3ffff);
    failures += destination[0] != 0x83e0;
    printf("LCDC capture sees regular BG before master brightness: %04x (expected 83e0)\n", destination[0]);

    IO16(0x6c) = 0;
    IO32(0x64) = 0xa4030000; /* source B with nonzero read offset */
    gpu2d_line(0);
    pixel("LCDC bank displays its first pixel", 0, 0, 62);
    failures += destination[0] != 0x801f;
    printf("LCDC capture ignores the read offset in VRAM display mode: %04x (expected 801f)\n", destination[0]);

    IO32(0) |= 0x80;
    IO32(0x64) = 0x80030000;
    gpu2d_line(0);
    pixel("VRAM remains displayed during forced blank", 0, 0, 62);
    failures += destination[0] != 0xffff;
    printf("LCDC capture receives a white BG/OBJ line in forced blank: %04x (expected ffff)\n", destination[0]);

    IO8(0x242) = 0;
    vram_control_written();
    IO32(0x64) = 0xa0030000;
    gpu2d_line(0);
    pixel("unmapped LCDC bank displays black", 0, 0, 0);
    failures += destination[0] != 0;
    printf("unmapped LCDC source B captures as transparent: %04x (expected 0000)\n", destination[0]);

    IO8(0x243) = 0;
    vram_control_written();
    destination[0] = 0x1234;
    IO32(0x64) = 0x80030000;
    gpu2d_line(0);
    failures += destination[0] != 0x1234;
    printf("unmapped LCDC destination stays unchanged: %04x (expected 1234)\n", destination[0]);
    gpu2d_line(128);
    failures += !(IO32(0x64) & 0x80000000u);
    gpu2d_vblank();
    failures += (IO32(0x64) & 0x80000000u) != 0;
}

static void effects(void)
{
    unsigned short *bg = window_host(0x05000000, 2);
    unsigned short *oam = window_host(0x07000000, 8);
    unsigned short *obj = window_host(0x06400000, 2);
    IO32(0) = (1u << 16) | (1u << 8) | 8;
    IO16(0x10) = 0;
    IO16(0x50) = 0x2041; /* alpha blending, BG0 over the backdrop */
    IO16(0x52) = 0x1000;
    *bg = 0;
    gpu3d_color[0][0] = 8;
    gpu3d_alpha[0][0] = 1;
    gpu2d_line(0);
    pixel("3D blend rounds half a channel level up", 0, 0, 1);
    gpu3d_alpha[0][0] = 31;
    gpu2d_line(0);
    pixel("opaque 3D keeps its own color with a second target", 0, 0, 8);

    IO32(0) = 1u << 16;
    IO16(0x50) = 0;
    IO16(0x6c) = 0x4001;
    gpu2d_line(0);
    pixel("master brightness rounds toward black", 0, 0, 3u * (1 + 64 + 4096));
    *bg = 1;
    IO16(0x6c) = 0x8001;
    gpu2d_line(0);
    pixel("master dimming rounds toward black", 0, 0, 1);

    *bg = 0;
    *obj = 0x801f;
    IO32(0) = (1u << 16) | (1u << 12) | (1u << 6);
    IO16(0x50) = 0x2000;
    IO16(0x6c) = 0;
    oam[0] = 0x0c00;
    oam[1] = 0;
    oam[2] = 7u << 12;
    gpu2d_line(0);
    pixel("bitmap OBJ uses its own 8/16 alpha", 0, 0, 31);
    oam[2] = 0;
    gpu2d_line(0);
    pixel("bitmap OBJ with zero attribute alpha is transparent", 0, 0, 0);
}

int main(void)
{
    if (window_init() || window_map(0x05000000, 0x03000000) || vram_init())
        return 2;
    IO8(0x240) = 0x81; /* VRAM A mapped as engine A BG */
    vram_control_written();
    unsigned char *tile = window_host(0x06000000, 64);
    unsigned short *palette = window_host(0x05000000, 130);
    for (int i = 1; i <= 64; i++) {
        tile[i - 1] = (unsigned char)i;
        palette[i] = (unsigned short)(i & 31);
    }
    text_mosaic();
    affine_mosaic();
    obj_mosaic();
    lcdc_capture();
    effects();
    return failures != 0;
}
