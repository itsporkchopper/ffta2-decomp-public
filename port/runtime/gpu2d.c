/* The 2D engines, drawn line by line (gpu2d.h). Register layout and rules
 * from GBATEK "DS Video" and "GBA LCD Video Controller": text, affine,
 * extended (16-bit map, 256-colour and direct bitmap) and large bitmap BGs;
 * OBJs (normal, affine, semi-transparent, window, bitmap; 1D and 2D
 * mapping; extended palettes); windows; colour effects; master brightness.
 * The 3D layer is BG0 of engine A when DISPCNT says so (gpu3d.c); display
 * capture writes into an LCDC bank. BG and OBJ mosaic follow the
 * scanline counters. Main-memory display and capture are pending. */
#include "gpu2d.h"

#include <string.h>

#include "io.h"
#include "vram.h"
#include "gpu3d.h"
#include "window.h"

unsigned int gpu2d_frame[2][GPU_H][GPU_W];
ComposeFrame gpu2d_compose_frame;

/* the affine BGs' internal reference points (BG2, BG3), per engine */
static int ref_x[2][2], ref_y[2][2];
static int bg_mosaic_y[2], bg_mosaic_y_max[2]; /* current line and height minus one */
static int obj_mosaic_y[2], obj_mosaic_count[2]; /* first line of the block and its counter */
static int capture_active;

static inline unsigned int r16(unsigned int e, unsigned int o) { return IO16(e * 0x1000 + o); }
static inline unsigned int r32(unsigned int e, unsigned int o) { return IO32(e * 0x1000 + o); }
static inline const unsigned char *mem(unsigned int a) { return window_host(a, 1); }
static inline unsigned int m16(unsigned int a) { const unsigned char *p = mem(a); return p[0] | p[1] << 8; }
static inline unsigned int m8(unsigned int a) { return *mem(a); }

static int sext28(unsigned int v) { return (int)(v << 4) >> 4; }

static void latch(int e)
{
    for (int b = 0; b < 2; b++) {
        ref_x[e][b] = sext28(r32(e, 0x28 + 0x10 * b));
        ref_y[e][b] = sext28(r32(e, 0x2c + 0x10 * b));
    }
}

void gpu2d_reset(void)
{
    memset(gpu2d_frame, 0, sizeof gpu2d_frame);
    memset(&gpu2d_compose_frame, 0, sizeof gpu2d_compose_frame);
    memset(bg_mosaic_y, 0, sizeof bg_mosaic_y);
    memset(bg_mosaic_y_max, 0, sizeof bg_mosaic_y_max);
    memset(obj_mosaic_y, 0, sizeof obj_mosaic_y);
    memset(obj_mosaic_count, 0, sizeof obj_mosaic_count);
    capture_active = 0;
    latch(0);
    latch(1);
}

void gpu2d_reference_written(unsigned int offset, unsigned int size)
{
    int e = offset >> 12;
    unsigned int start = offset & 0xfff, end = start + size;
    for (int b = 0; b < 2; b++) {
        unsigned int x = 0x28 + 0x10 * b, y = x + 4;
        if (start < x + 4 && end > x)
            ref_x[e][b] = sext28(r32(e, x));
        if (start < y + 4 && end > y)
            ref_y[e][b] = sext28(r32(e, y));
    }
}

int gpu2d_top_engine(void)
{
    return (IO16(0x304) & 0x8000) ? 0 : 1;
}

/* ---- palettes ---- */

static unsigned int bg_palette(int e, unsigned int index)
{
    return m16(0x05000000 + 0x400 * e + 2 * index);
}

static unsigned int obj_palette(int e, unsigned int index)
{
    return m16(0x05000200 + 0x400 * e + 2 * index);
}

/* an extended palette slot's bank bytes (BG: slots 0-3 of 8 KB; OBJ: one 8 KB) */
static const unsigned char *ext_palette(int e, int obj, unsigned int slot)
{
    int want = obj ? (e ? VRAM_BOBJ_EXTPAL : VRAM_AOBJ_EXTPAL) : (e ? VRAM_BBG_EXTPAL : VRAM_ABG_EXTPAL);
    for (int b = 0; b < VRAM_BANKS; b++) {
        VramPlace p = vram_place(b);
        if (p.use != want)
            continue;
        size_t n = vram_bank_size(b);
        if (obj)
            return vram_bank(b);
        if (slot >= p.slot && (slot - p.slot) * 0x2000 < n)
            return vram_bank(b) + (slot - p.slot) * 0x2000;
    }
    return 0;
}

static unsigned int ext16(const unsigned char *p, unsigned int index)
{
    return p ? (p[2 * index] | p[2 * index + 1] << 8) : 0;
}

/* ---- one line of one layer: colour (bit 15 set where opaque) ---- */

typedef struct {
    unsigned short c[GPU_W];
    unsigned char prio[GPU_W], flags[GPU_W], alpha[GPU_W];
} Line;
enum { PX_OPAQUE = 1, PX_SEMI = 2, PX_OBJWIN = 4, PX_OBJ_COVERAGE = 8, PX_OBJ_MOSAIC = 16 };

static void text_bg(int e, int bg, int y, unsigned short *out)
{
    unsigned int disp = r32(e, 0), cnt = r16(e, 8 + 2 * bg);
    unsigned int base = e ? 0x06200000 : 0x06000000;
    unsigned int screen = base + (e ? 0 : ((disp >> 27) & 7) * 0x10000) + ((cnt >> 8) & 31) * 0x800;
    unsigned int chars = base + (e ? 0 : ((disp >> 24) & 7) * 0x10000) + ((cnt >> 2) & 15) * 0x4000;
    unsigned int wide = (cnt >> 14) & 1 ? 512 : 256, tall = (cnt >> 15) & 1 ? 512 : 256;
    unsigned int hofs = r16(e, 0x10 + 4 * bg) & 511, vofs = r16(e, 0x12 + 4 * bg) & 511;
    int colors256 = (cnt >> 7) & 1;
    int extpal = colors256 && (disp >> 30) & 1;
    unsigned int slot = bg < 2 && (cnt & 0x2000) ? bg + 2 : bg;
    const unsigned char *ep = extpal ? ext_palette(e, 0, slot) : 0;
    if (cnt & 0x40)
        y -= bg_mosaic_y[e];
    unsigned int ty = (vofs + y) & (tall - 1);
    for (int x = 0; x < GPU_W; x++) {
        unsigned int tx = (hofs + x) & (wide - 1);
        unsigned int block = (tx >> 8) + (ty >> 8) * (wide >> 8);
        unsigned int entry = m16(screen + block * 0x800 + (((ty & 255) >> 3) * 32 + ((tx & 255) >> 3)) * 2);
        unsigned int px = tx & 7, py = ty & 7;
        if (entry & 0x400) px = 7 - px;
        if (entry & 0x800) py = 7 - py;
        unsigned int tile = entry & 0x3ff, pal = entry >> 12, index;
        if (colors256) {
            index = m8(chars + tile * 64 + py * 8 + px);
            if (!index) { out[x] = 0; continue; }
            out[x] = 0x8000 | (ep ? ext16(ep, pal * 256 + index) : bg_palette(e, index));
        } else {
            index = (m8(chars + tile * 32 + py * 4 + (px >> 1)) >> ((px & 1) * 4)) & 15;
            if (!index) { out[x] = 0; continue; }
            out[x] = 0x8000 | bg_palette(e, pal * 16 + index);
        }
    }
}

/* affine (8-bit map), extended (16-bit map or bitmap) and large bitmap BGs */
static void affine_bg(int e, int bg, int kind, unsigned short *out)
{
    unsigned int disp = r32(e, 0), cnt = r16(e, 8 + 2 * bg);
    unsigned int base = e ? 0x06200000 : 0x06000000;
    unsigned int screen = base + (e ? 0 : ((disp >> 27) & 7) * 0x10000) + ((cnt >> 8) & 31) * 0x800;
    unsigned int chars = base + (e ? 0 : ((disp >> 24) & 7) * 0x10000) + ((cnt >> 2) & 15) * 0x4000;
    int b = bg - 2;
    int pa = (short)r16(e, 0x20 + 0x10 * b), pc = (short)r16(e, 0x24 + 0x10 * b);
    int wrap = (cnt >> 13) & 1;
    unsigned int size = (cnt >> 14) & 3;
    unsigned int w, h;
    /* kind: 1 affine, 2 extended, 3 large bitmap */
    int bitmap = kind == 3 || (kind == 2 && (cnt & 0x80));
    if (kind == 3) {
        w = size & 1 ? 512 : 1024; h = size & 1 ? 1024 : 512;
    } else if (bitmap) {
        static const unsigned int bw[4] = {128, 256, 512, 512}, bh[4] = {128, 256, 256, 512};
        w = bw[size]; h = bh[size];
    } else {
        w = h = 128u << size;
    }
    int direct = bitmap && kind == 2 && (cnt & 4);
    unsigned int bmbase = base + ((cnt >> 8) & 31) * 0x4000;
    int extpal = kind == 2 && !bitmap && (disp >> 30) & 1;
    const unsigned char *ep = extpal ? ext_palette(e, 0, bg) : 0;
    int fx = ref_x[e][b], fy = ref_y[e][b];
    if (cnt & 0x40) {
        fx -= (short)r16(e, 0x22 + 0x10 * b) * bg_mosaic_y[e];
        fy -= (short)r16(e, 0x26 + 0x10 * b) * bg_mosaic_y[e];
    }
    for (int x = 0; x < GPU_W; x++, fx += pa, fy += pc) {
        int sx = fx >> 8, sy = fy >> 8;
        if (wrap) {
            sx &= w - 1; sy &= h - 1;
        } else if (sx < 0 || sy < 0 || sx >= (int)w || sy >= (int)h) {
            out[x] = 0;
            continue;
        }
        unsigned int c = 0;
        if (direct) {
            c = m16(bmbase + (sy * w + sx) * 2);
            out[x] = (c & 0x8000) ? c : 0;
            continue;
        }
        if (bitmap) {
            unsigned int index = m8((kind == 3 ? base : bmbase) + sy * w + sx);
            out[x] = index ? 0x8000 | bg_palette(e, index) : 0;
            continue;
        }
        if (kind == 1) {
            unsigned int tile = m8(screen + (sy >> 3) * (w >> 3) + (sx >> 3));
            unsigned int index = m8(chars + tile * 64 + (sy & 7) * 8 + (sx & 7));
            out[x] = index ? 0x8000 | bg_palette(e, index) : 0;
            continue;
        }
        unsigned int entry = m16(screen + ((sy >> 3) * (w >> 3) + (sx >> 3)) * 2);
        unsigned int px = sx & 7, py = sy & 7;
        if (entry & 0x400) px = 7 - px;
        if (entry & 0x800) py = 7 - py;
        unsigned int index = m8(chars + (entry & 0x3ff) * 64 + py * 8 + px);
        if (!index) { out[x] = 0; continue; }
        c = ep ? ext16(ep, (entry >> 12) * 256 + index) : bg_palette(e, index);
        out[x] = 0x8000 | c;
    }
}

/* ---- OBJs ---- */

static const unsigned char obj_w[3][4] = {{8, 16, 32, 64}, {16, 32, 32, 64}, {8, 8, 16, 32}};
static const unsigned char obj_h[3][4] = {{8, 16, 32, 64}, {8, 8, 16, 32}, {16, 32, 32, 64}};

static void objs(int e, int y, Line *L)
{
    unsigned int disp = r32(e, 0);
    const unsigned short *oam = window_host(0x07000000 + 0x400 * e, 0x400);
    unsigned int vram = e ? 0x06600000 : 0x06400000, vram_mask = e ? 0x1ffff : 0x3ffff;
    const unsigned char *ep = (disp >> 31) & 1 ? ext_palette(e, 1, 0) : 0;
    memset(L, 0, sizeof *L);

    /* Back to front so an opaque pixel overwrites a fragment underneath.
     * The first transparent fragment still contributes coverage for mosaic. */
    for (int priority = 3; priority >= 0; priority--) {
        for (int n = 127; n >= 0; n--) {
            const unsigned short *attr = oam + 4 * n;
            unsigned int a0 = attr[0], a1 = attr[1], a2 = attr[2];
            if (((a2 >> 10) & 3) != (unsigned int)priority)
                continue;
            int affine = (a0 >> 8) & 1;
            if (!affine && (a0 & 0x200))
                continue; /* disabled */
            unsigned int shape = (a0 >> 14) & 3, size = (a1 >> 14) & 3;
            if (shape == 3)
                continue;
            int w = obj_w[shape][size], h = obj_h[shape][size];
            int bw = w, bh = h;
            if (affine && (a0 & 0x200)) { bw *= 2; bh *= 2; }
            int oy = a0 & 255, ox = a1 & 511;
            if (ox >= 256) ox -= 512;
            int row = (y - oy) & 255;
            if (row >= bh)
                continue;
            unsigned int mode = (a0 >> 10) & 3;
            int mosaic = (a0 & 0x1000) && mode != 2;
            if (mosaic)
                row = (obj_mosaic_y[e] - oy) & 255;
            unsigned int coverage = PX_OBJ_COVERAGE | (mosaic ? PX_OBJ_MOSAIC : 0);
            int c256 = (a0 >> 13) & 1;
            unsigned int tile = a2 & 0x3ff, pal = a2 >> 12;
            if (mode == 3 && (!pal || (disp & 0x60) == 0x60))
                continue;
            int pa = 0x100, pb = 0, pc = 0, pd = 0x100;
            if (affine) {
                const unsigned short *matrix = oam + ((a1 >> 9) & 31) * 16;
                pa = (short)matrix[3]; pb = (short)matrix[7];
                pc = (short)matrix[11]; pd = (short)matrix[15];
            }
            for (int bx = 0; bx < bw; bx++) {
                int sx = ox + bx;
                if (sx < 0 || sx >= GPU_W)
                    continue;
                int tx, ty;
                if (affine) {
                    int cx = bx - bw / 2, cy = row - bh / 2;
                    tx = ((pa * cx + pb * cy) >> 8) + w / 2;
                    ty = ((pc * cx + pd * cy) >> 8) + h / 2;
                    if (tx < 0 || ty < 0 || tx >= w || ty >= h)
                        continue;
                } else {
                    tx = (a1 & 0x1000) ? w - 1 - bx : bx;
                    ty = (a1 & 0x2000) ? h - 1 - row : row;
                }
                unsigned int c = 0;
                if (mode == 3) { /* bitmap OBJ */
                    unsigned int at;
                    if (disp & 0x40) {
                        at = tile * (128u << ((disp >> 22) & 1)) + (ty * w + tx) * 2;
                    } else if (disp & 0x20) {
                        at = (tile & 0x1f) * 0x10 + (tile & ~0x1fu) * 0x80 + (ty * 256 + tx) * 2;
                    } else {
                        at = (tile & 0x0f) * 0x10 + (tile & ~0x0fu) * 0x80 + (ty * 128 + tx) * 2;
                    }
                    c = m16(vram + (at & vram_mask));
                } else {
                    unsigned int index, at;
                    unsigned int cell = (ty >> 3) * (w >> 3) + (tx >> 3);
                    if (disp & 0x10) {
                        at = tile * (32u << ((disp >> 20) & 3)) + cell * (c256 ? 64 : 32);
                    } else {
                        at = (tile + (ty >> 3) * 32) * 32 + (tx >> 3) * (c256 ? 64 : 32);
                    }
                    if (c256) {
                        at += (ty & 7) * 8 + (tx & 7);
                        index = m8(vram + (at & vram_mask));
                        if (index)
                            c = 0x8000 | (ep ? ext16(ep, pal * 256 + index) : obj_palette(e, index));
                    } else {
                        at += (ty & 7) * 4 + ((tx & 7) >> 1);
                        index = (m8(vram + (at & vram_mask)) >> ((tx & 1) * 4)) & 15;
                        if (index)
                            c = 0x8000 | obj_palette(e, pal * 16 + index);
                    }
                }
                if (mode == 2) {
                    if (c & 0x8000)
                        L->flags[sx] |= PX_OBJWIN;
                } else if (c & 0x8000) {
                    L->c[sx] = (unsigned short)c;
                    L->prio[sx] = (unsigned char)priority;
                    L->alpha[sx] = mode == 3 ? (unsigned char)(pal + 1) : 0;
                    L->flags[sx] = (L->flags[sx] & PX_OBJWIN) | coverage | PX_OPAQUE |
                                   (mode == 1 || mode == 3 ? PX_SEMI : 0);
                } else if (!(L->flags[sx] & PX_OBJ_COVERAGE)) {
                    L->flags[sx] |= coverage;
                }
            }
        }
    }

    int width = ((r16(e, 0x4c) >> 8) & 15) + 1;
    int sample = 0;
    for (int x = 1; width > 1 && x < GPU_W; x++) {
        if (x % width && (L->flags[sample] & L->flags[x] & PX_OBJ_MOSAIC)) {
            L->c[x] = L->c[sample];
            L->prio[x] = L->prio[sample];
            L->alpha[x] = L->alpha[sample];
            L->flags[x] = (L->flags[x] & PX_OBJWIN) | (L->flags[sample] & ~PX_OBJWIN);
        } else {
            sample = x;
        }
    }
}

/* ---- composition ---- */

static unsigned int rgb5(unsigned int c18)
{
    return ((c18 >> 1) & 0x1f) | ((c18 >> 7) & 0x1f) << 5 | ((c18 >> 13) & 0x1f) << 10;
}

/* the layers a window region enables (bits 0-3 BGs, 4 OBJ, 5 effects) */
static unsigned int window_mask(int e, int x, int y, unsigned int objwin)
{
    unsigned int disp = r32(e, 0);
    if (!(disp & 0xe000))
        return 0x3f;
    for (int w = 0; w < 2; w++) {
        if (!(disp & (0x2000u << w)))
            continue;
        unsigned int hr = r16(e, 0x40 + 2 * w), vr = r16(e, 0x44 + 2 * w);
        int x1 = hr >> 8, x2 = hr & 255, y1 = vr >> 8, y2 = vr & 255;
        int inx = x1 <= x2 ? (x >= x1 && x < x2) : (x >= x1 || x < x2);
        int iny = y1 <= y2 ? (y >= y1 && y < y2) : (y >= y1 || y < y2);
        if (inx && iny)
            return (r16(e, 0x48) >> (8 * w)) & 0x3f;
    }
    if ((disp & 0x8000) && objwin)
        return (r16(e, 0x4a) >> 8) & 0x3f;
    return r16(e, 0x4a) & 0x3f;
}

static unsigned int composed[GPU_W]; /* 18-bit */

/* display capture (DISPCAPCNT, 0x04000064; GBATEK "DS Display Capture"):
 * from line 0 of a frame that starts with it enabled, each line of source
 * A (engine A's picture or the 3D layer) and/or source B (a VRAM bank) is
 * written into an LCDC bank. The capture enable is latched on line 0 and
 * cleared at VBlank. The main-memory display FIFO as source B is pending. */

void gpu2d_vblank(void)
{
    if (capture_active) {
        IO32(0x64) &= ~0x80000000u;
        capture_active = 0;
    }
}

static void capture_line(int y)
{
    unsigned int capture = IO32(0x64), disp = r32(0, 0);
    static const int cw[4] = {128, 256, 256, 256}, ch[4] = {128, 64, 128, 192};
    unsigned int size = (capture >> 20) & 3;
    int w = cw[size], dst_bank = (capture >> 16) & 3, src_bank = (disp >> 18) & 3;
    if (y >= ch[size] || vram_place(dst_bank).use != VRAM_LCDC)
        return;
    unsigned int eva = capture & 31, evb = (capture >> 8) & 31, sel = (capture >> 29) & 3;
    if (eva > 16) eva = 16;
    if (evb > 16) evb = 16;
    unsigned char *dst = vram_bank(dst_bank);
    unsigned int woff = ((capture >> 18) & 3) * 0x8000;
    const unsigned char *srcb = NULL;
    if (!(capture & (1u << 25)) && vram_place(src_bank).use == VRAM_LCDC)
        srcb = vram_bank(src_bank);
    unsigned int roff = ((disp >> 16) & 3) == 2 ? 0 : ((capture >> 26) & 3) * 0x8000;
    for (int x = 0; x < w; x++) {
        unsigned int a, aa, b, ba;
        if (capture & (1u << 24)) { a = rgb5(gpu3d_color[y][x]); aa = gpu3d_alpha[y][x] != 0; }
        else { a = rgb5(composed[x]); aa = 1; }
        unsigned int at = (roff + (unsigned)(y * 256 + x) * 2) & 0x1ffff;
        b = srcb ? srcb[at] | srcb[at + 1] << 8 : 0;
        ba = (b >> 15) & 1;
        unsigned int c, ca;
        if (sel == 0) { c = a; ca = aa; }
        else if (sel == 1) { c = b; ca = ba; }
        else {
            c = 0;
            for (int k = 0; k < 15; k += 5) {
                unsigned int v = (((a >> k) & 31) * aa * eva + ((b >> k) & 31) * ba * evb + 8) >> 4;
                c |= (v > 31 ? 31 : v) << k;
            }
            ca = (aa && eva) || (ba && evb);
        }
        unsigned int wat = (woff + (unsigned)(y * w + x) * 2) & 0x1ffff;
        dst[wat] = (unsigned char)c;
        dst[wat + 1] = (unsigned char)((c >> 8 & 0x7f) | ca << 7);
    }
}

static void compose_line(int e, int y, unsigned int *out)
{
    unsigned int disp = r32(e, 0);
    ComposeLine *state = &gpu2d_compose_frame.scanlines[e][y];
    ComposePixel *pixels = gpu2d_compose_frame.pixels[e][y];
    if (disp & 0x80) { /* forced blank supplies a white BG/OBJ line */
        state->display = COMPOSE_BLANK;
        for (int x = 0; x < GPU_W; x++) out[x] = 0x3ffff;
        return;
    }
    static unsigned short bgl[4][GPU_W];
    static unsigned char a3d[GPU_W];
    static unsigned int c3d[GPU_W]; /* the 3D layer's own 6-bit colour */
    int three_d = e == 0 && (disp & 8) && (disp & (1u << 8));
    memset(a3d, 0, sizeof a3d);
    static Line ol;
    unsigned int mode = disp & 7;
    int kinds[4] = {0, 0, 0, 0}; /* 0 text, 1 affine, 2 extended, 3 large bitmap, -1 none */
    static const signed char table[8][4] = {
        {0, 0, 0, 0}, {0, 0, 0, 1}, {0, 0, 1, 1}, {0, 0, 0, 2},
        {0, 0, 1, 2}, {0, 0, 2, 2}, {-1, -1, 3, -1}, {-1, -1, -1, -1},
    };
    unsigned int on = (disp >> 8) & 0x1f;
    for (int b = 0; b < 4; b++) {
        kinds[b] = table[mode][b];
        if (mode == 6 && b == 0) kinds[b] = 0;
        if (!(on & (1u << b)) || kinds[b] < 0) { memset(bgl[b], 0, sizeof bgl[b]); continue; }
        if (b == 0 && e == 0 && (disp & 8)) { /* the 3D layer, scrolled by BG0HOFS */
            int hofs = (int)(r16(0, 0x10) << 23) >> 23; /* 9-bit signed */
            for (int x = 0; x < GPU_W; x++) {
                int sx = (x + hofs) & 511;
                a3d[x] = sx < GPU_W ? gpu3d_alpha[y][sx] : 0;
                c3d[x] = sx < GPU_W ? gpu3d_color[y][sx] : 0;
                bgl[0][x] = a3d[x] ? 0x8000 : 0;
            }
            continue;
        }
        if (kinds[b] == 0) text_bg(e, b, y, bgl[b]);
        else affine_bg(e, b, kinds[b], bgl[b]);
        if (r16(e, 8 + 2 * b) & 0x40) {
            int width = (r16(e, 0x4c) & 15) + 1;
            /* Copy the sample at the left of each block, including its opacity.
             * The window test below still uses the destination pixel. */
            for (int x = 1; width > 1 && x < GPU_W; x++)
                if (x % width)
                    bgl[b][x] = bgl[b][x - 1];
        }
    }
    if (on & 0x10) objs(e, y, &ol);
    else memset(&ol, 0, sizeof ol);

    state->display = COMPOSE_BGOBJ;
    state->three_d = three_d;
    state->three_d_scroll = r16(e, 0x10) & 511;
    const RasterInput *raster = three_d ? gpu3d_raster_input() : NULL;
    state->raster_serial = raster ? raster->serial : 0;
    state->effects = r16(e, 0x50);
    state->priority = 0;
    for (int b = 0; b < 4; b++)
        state->priority |= (r16(e, 8 + b * 2) & 3) << (b * 2);
    unsigned int eva = r16(e, 0x52) & 31, evb = (r16(e, 0x52) >> 8) & 31, evy = r16(e, 0x54) & 31;
    if (eva > 16) eva = 16;
    if (evb > 16) evb = 16;
    if (evy > 16) evy = 16;
    state->weights = eva | evb << 5 | evy << 10;
    state->backdrop = compose_rgb6(bg_palette(e, 0));
    for (int x = 0; x < GPU_W; x++) {
        unsigned int mask = window_mask(e, x, y, ol.flags[x] & PX_OBJWIN);
        unsigned int object = (ol.flags[x] & PX_OPAQUE) ? ol.c[x] | 0x8000u : 0;
        object |= (unsigned int)ol.prio[x] << 16 | (unsigned int)ol.alpha[x] << 19 | mask << 24;
        if (ol.flags[x] & PX_SEMI)
            object |= 1u << 18;
        ComposePixel pixel = {
            bgl[0][x] | (unsigned int)bgl[1][x] << 16,
            bgl[2][x] | (unsigned int)bgl[3][x] << 16,
            (c3d[x] & 0x3ffff) | (unsigned int)a3d[x] << 18,
            object,
        };
        pixels[x] = pixel;
        out[x] = compose_bgobj(*state, pixel);
    }
}

static void engine_line(int e, int y)
{
    unsigned int disp = r32(e, 0);
    unsigned int *out = gpu2d_frame[e][y];
    ComposeLine *state = &gpu2d_compose_frame.scanlines[e][y];
    ComposePixel *pixels = gpu2d_compose_frame.pixels[e][y];
    state->brightness = r16(e, 0x6c);
    unsigned int dmode = (disp >> 16) & (e ? 1 : 3);
    int capture_2d = e == 0 && capture_active && !(IO32(0x64) & (1u << 24)) &&
        ((IO32(0x64) >> 29) & 3) != 1;
    if (capture_2d)
        compose_line(e, y, composed);
    if (dmode == 0) { /* display off: white */
        state->display = COMPOSE_OFF;
        for (int x = 0; x < GPU_W; x++) out[x] = 0x3ffff;
        return;
    }
    if (dmode == 2) {
        state->display = COMPOSE_VRAM;
        int bank = (disp >> 18) & 3;
        if (vram_place(bank).use == VRAM_LCDC) {
            const unsigned char *p = vram_bank(bank) + y * GPU_W * 2;
            for (int x = 0; x < GPU_W; x++) {
                unsigned int color = p[x * 2] | p[x * 2 + 1] << 8;
                pixels[x].layers01 = color;
                out[x] = compose_rgb6(color);
            }
        } else {
            memset(out, 0, GPU_W * sizeof *out);
            memset(pixels, 0, GPU_W * sizeof *pixels);
        }
    } else if (capture_2d) {
        memcpy(out, composed, sizeof composed);
    } else {
        compose_line(e, y, out);
    }
    /* master brightness */
    unsigned int mm = state->brightness >> 14;
    if (mm == 1 || mm == 2)
        for (int x = 0; x < GPU_W; x++) out[x] = compose_brightness(out[x], state->brightness);
}

void gpu2d_line(int line)
{
    if (line < 0 || line >= GPU_H)
        return;
    if (line == 0)
        capture_active = IO32(0x64) >> 31;
    for (int e = 0; e < 2; e++) {
        int mosaic_height = (r16(e, 0x4c) >> 4) & 15;
        if (line == 0) {
            latch(e);
            bg_mosaic_y[e] = 0;
            bg_mosaic_y_max[e] = mosaic_height;
            obj_mosaic_y[e] = obj_mosaic_count[e] = 0;
        }
        engine_line(e, line);
        if (e == 0 && capture_active)
            capture_line(line);
        if (!(r32(e, 0) & 0x80)) {
            if (bg_mosaic_y[e] == bg_mosaic_y_max[e]) {
                bg_mosaic_y[e] = 0;
                bg_mosaic_y_max[e] = mosaic_height;
            } else {
                bg_mosaic_y[e]++;
            }
        }
        if (obj_mosaic_count[e] == (int)(r16(e, 0x4c) >> 12)) {
            obj_mosaic_y[e] = line + 1;
            obj_mosaic_count[e] = 0;
        } else {
            obj_mosaic_count[e] = (obj_mosaic_count[e] + 1) & 15;
        }
        /* the affine reference points step by PB and PD each line */
        for (int b = 0; b < 2; b++) {
            ref_x[e][b] += (short)r16(e, 0x22 + 0x10 * b);
            ref_y[e][b] += (short)r16(e, 0x26 + 0x10 * b);
        }
    }
}

void gpu2d_screens_rgb(unsigned char *out)
{
    int top = gpu2d_top_engine();
    int power = IO16(0x304);
    for (int s = 0; s < 2; s++) {
        int e = s == 0 ? top : 1 - top;
        int lit = (power & 1) && (power & (e ? 0x200 : 0x2));
        for (int y = 0; y < GPU_H; y++)
            for (int x = 0; x < GPU_W; x++) {
                unsigned int c = lit ? gpu2d_frame[e][y][x] : 0;
                unsigned char *p = out + ((s * GPU_H + y) * GPU_W + x) * 3;
                for (int k = 0; k < 3; k++) {
                    unsigned int v = (c >> (6 * k)) & 63; /* 6 bits a channel to 8, as melonDS */
                    p[k] = (unsigned char)(v << 2 | v >> 4);
                }
            }
    }
}
