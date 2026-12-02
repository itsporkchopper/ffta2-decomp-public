/* The 3D engine (gpu3d.h), from GBATEK "DS 3D Video". The geometry side
 * keeps the DS's 20.12 fixed point (matrices, vertices, the result
 * registers); the rasterizer works in floats. Implemented: every geometry
 * command, the four matrix stacks, lighting, texture-coordinate transforms,
 * the four primitive types, clipping against the view volume, culling, the
 * viewport, Z and W buffering, the seven texture formats with repeat/flip/
 * clamp, modulate/decal/toon modes, alpha test and blending, opaque-then-
 * translucent order, box/position/vector tests, toon and highlight
 * shading, depth fog, edge colors, shadow masks and anti-aliasing.
 * The clear bitmap is pending. */
#include "gpu3d.h"

#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "battle_wide.h"
#include "io.h"
#include "vram.h"

typedef long long s64;
typedef int Mtx[16]; /* row-major, 20.12: v' = v * M */

unsigned int gpu3d_color[192][256];
unsigned char gpu3d_alpha[192][256];

/* ---- geometry state ---- */

static Mtx proj, pos, vec, tex, clip;
static Mtx proj_stack[1], pos_stack[32], vec_stack[32], tex_stack[1];
static int proj_sp, pos_sp, tex_sp, stack_overflow;
static int mtx_mode;
static int clip_dirty = 1;

static int vtx[3];                 /* the last vertex (4.12), for VTX_XY etc. */
static int vcolor[3];              /* RGB5 from the color and lighting commands */
static int raw_s, raw_t, cur_s, cur_t;
static unsigned int poly_attr, poly_attr_pending, tex_param, pltt_base;
static int diffuse[3], ambient[3], specular[3], emission[3], set_vtx_color, shine_table;
static unsigned char shininess[128];
static int light_vec[4][3], light_col[4][3];
static int prim_type = -1, prim_count;
static unsigned int viewport = 0xbfff0000; /* 0,0 - 255,191 */

#define MAX_POLY RASTER_MAX_POLYGONS
#define MAX_VERT RASTER_MAX_VERTICES
typedef RasterVertex Vert;
typedef RasterPolygon Poly;
typedef struct { float x, y; } ProjectionPoint;
static Poly lists[2][MAX_POLY], wide_lists[2][MAX_POLY];
static ProjectionPoint stock_projection[2][MAX_POLY][MAX_VERT];
static int stock_fractional[2];
static int nwide[2];
static float wide_clip_edge = (float)RASTER_WIDE_CROP / RASTER_WIDE_SCALE;
static int nlist[2], building;     /* building: the list the geometry fills */
static int swap_pending, swap_param;
static int w_buffer[2], manual_sort[2];

/* a primitive's vertices before clipping: clip-space x, y, z, w and attributes */
typedef struct { int c[4], rgb[3], s, t; } CVert;
static CVert strip[4];
static int nstrip, strip_index;

/* ---- matrices ---- */

static void mtx_identity(Mtx m)
{
    memset(m, 0, sizeof(Mtx));
    m[0] = m[5] = m[10] = m[15] = 1 << 12;
}

static void mtx_mult(Mtx out, const Mtx a, const Mtx b) /* out = a * b */
{
    Mtx r;
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++) {
            s64 s = 0;
            for (int k = 0; k < 4; k++)
                s += (s64)a[i * 4 + k] * b[k * 4 + j];
            r[i * 4 + j] = (int)(s >> 12);
        }
    memcpy(out, r, sizeof r);
}

static void update_clip(void)
{
    if (clip_dirty) {
        mtx_mult(clip, pos, proj);
        clip_dirty = 0;
    }
}

/* the current matrix (or matrices) a load/multiply applies to */
static void apply(const Mtx m, int multiply, int to_vector)
{
    switch (mtx_mode) {
    case 0:
        if (multiply) mtx_mult(proj, m, proj); else memcpy(proj, m, sizeof(Mtx));
        break;
    case 1:
        if (multiply) mtx_mult(pos, m, pos); else memcpy(pos, m, sizeof(Mtx));
        break;
    case 2:
        if (multiply) mtx_mult(pos, m, pos); else memcpy(pos, m, sizeof(Mtx));
        if (to_vector) {
            if (multiply) mtx_mult(vec, m, vec); else memcpy(vec, m, sizeof(Mtx));
        }
        break;
    case 3:
        if (multiply) mtx_mult(tex, m, tex); else memcpy(tex, m, sizeof(Mtx));
        break;
    }
    clip_dirty = 1;
}

/* ---- vertices and polygons ---- */

static int sext(unsigned int v, int bits) { return (int)(v << (32 - bits)) >> (32 - bits); }

static void transform_tex_vertex(void)
{
    if ((tex_param >> 30) == 3) { /* vertex source */
        cur_s = (int)(((s64)vtx[0] * tex[0] + (s64)vtx[1] * tex[4] + (s64)vtx[2] * tex[8]) >> 24) + raw_s;
        cur_t = (int)(((s64)vtx[0] * tex[1] + (s64)vtx[1] * tex[5] + (s64)vtx[2] * tex[9]) >> 24) + raw_t;
    }
}

static int clip_value(int outside, int inside, s64 distance, s64 span)
{
    return outside + (int)(((s64)inside - outside) * distance / span);
}

static int clip_poly(const CVert *in, int n, CVert *out, int *far_hit, int wide)
{
    CVert buf[2][MAX_VERT + 8];
    memcpy(buf[0], in, sizeof(CVert) * n);
    int cur = 0;
    for (int plane = 0; plane < 6; plane++) {
        int axis = 2 - (plane >> 1);  /* Z, then Y, then X */
        int sign = (plane & 1) ? -1 : 1;
        CVert *src = buf[cur], *dst = buf[cur ^ 1];
        int m = 0;
        for (int i = 0; i < n; i++) {
            CVert *a = &src[i], *b = &src[(i + 1) % n];
            /* The battle camera has 4/3 of the DS's horizontal coverage.
             * Keep the original Y/Z planes and unrounded clip coordinates. */
            int expand = wide && axis == 0;
            int w_factor = expand ? 4 : 1, axis_factor = expand ? 3 : 1;
            s64 da = (s64)a->c[3] * w_factor - (s64)sign * a->c[axis] * axis_factor;
            s64 db = (s64)b->c[3] * w_factor - (s64)sign * b->c[axis] * axis_factor;
            if (da >= 0)
                dst[m++] = *a;
            if ((da >= 0) != (db >= 0)) {
                if (axis == 2 && sign > 0)
                    *far_hit = 1;
                const CVert *outside = da < 0 ? a : b, *inside = da < 0 ? b : a;
                s64 distance = da < 0 ? da : db;
                s64 span = da < 0 ? da - db : db - da;
                CVert v;
                for (int k = 0; k < 4; k++)
                    v.c[k] = clip_value(outside->c[k], inside->c[k], distance, span);
                v.c[axis] = (int)((s64)sign * v.c[3] * w_factor / axis_factor);
                for (int k = 0; k < 3; k++)
                    v.rgb[k] = clip_value(outside->rgb[k], inside->rgb[k], distance, span);
                v.s = clip_value(outside->s, inside->s, distance, span);
                v.t = clip_value(outside->t, inside->t, distance, span);
                if (m < MAX_VERT + 8) dst[m++] = v;
            }
        }
        /* Both planes of an axis are clipped before restoring the RGB5 bias. */
        if (plane & 1)
            for (int i = 0; i < m; i++)
                for (int k = 0; k < 3; k++)
                    dst[i].rgb[k] = (dst[i].rgb[k] & ~0xfff) | 0xfff;
        n = m;
        cur ^= 1;
        if (n == 0)
            return 0;
    }
    if (n > MAX_VERT) n = MAX_VERT;
    memcpy(out, buf[cur], sizeof(CVert) * n);
    return n;
}

static void texture_bounds(Poly *p, const CVert *vertices, int count)
{
    int min_s = vertices[0].s, max_s = min_s;
    int min_t = vertices[0].t, max_t = min_t;
    for (int i = 1; i < count; i++) {
        if (vertices[i].s < min_s) min_s = vertices[i].s;
        if (vertices[i].s > max_s) max_s = vertices[i].s;
        if (vertices[i].t < min_t) min_t = vertices[i].t;
        if (vertices[i].t > max_t) max_t = vertices[i].t;
    }
    int limit_s = !(p->tex_param & 0x10000) && min_s < max_s;
    int limit_t = !(p->tex_param & 0x20000) && min_t < max_t;
    p->texel_min[0] = limit_s ? min_s >> 4 : INT_MIN;
    p->texel_max[0] = limit_s ? (max_s - 1) >> 4 : INT_MAX;
    p->texel_min[1] = limit_t ? min_t >> 4 : INT_MIN;
    p->texel_max[1] = limit_t ? (max_t - 1) >> 4 : INT_MAX;
}

static void emit_polygon_into(const CVert *pv, int n, int reversed, Poly *polys, int *count,
                              int wide, BattleGeometry scope)
{
    if (*count >= MAX_POLY)
        return;
    CVert c[MAX_VERT + 8];
    int far_hit = 0;
    int original_count = n;
    n = clip_poly(pv, n, c, &far_hit, wide && scope != BATTLE_HUD && scope != BATTLE_UI);
    if (n < 3)
        return;
    if (far_hit && !(poly_attr & 0x1000))
        return;
    Poly *p = &polys[*count];
    ProjectionPoint *projection = wide ? NULL : stock_projection[building][*count];
    int fractional = 0;
    unsigned int left = viewport & 255, bottom = (191u - ((viewport >> 8) & 255)) & 255;
    unsigned int right = (viewport >> 16) & 255, top = (191u - (viewport >> 24)) & 255;
    unsigned int width = (right - left + 1) & 511, height = (bottom - top + 1) & 255;
    /* Widescreen world geometry can retain fractions of a DS pixel. */
    int subpixel = wide && scope == BATTLE_WORLD;
    unsigned int first_w = c[0].c[3] & 0xffffff;
    int linear_w = (first_w & 127) == 0;
    double area = 0;
    p->ymin = 1e9f; p->ymax = -1e9f;
    for (int i = 0; i < n; i++) {
        unsigned int w = c[i].c[3] & 0xffffff;
        const CVert *next = &c[(i + 1) % n];
        unsigned int next_w = next->c[3] & 0xffffff;
        if (!w || !next_w)
            return;
        linear_w &= w == first_w;
        /* Cull with clip coordinates, before truncating the viewport positions. */
        area += ((double)c[i].c[0] * next->c[1] - (double)next->c[0] * c[i].c[1]) /
                ((double)w * next_w);
        /* The geometry engine truncates the signed quotient before biasing
         * it. At the far plane this gives 0xfffe00, below maximum clear Z. */
        s64 z = ((s64)c[i].c[2] * 0x4000 / w + 0x3fff) * 0x200;
        s64 x = (s64)c[i].c[0] + w;
        unsigned int y = w - c[i].c[1], den = w;
        if (w > 0xffff) {
            x >>= 1;
            y >>= 1;
            den >>= 1;
        }
        den *= 2;
        Vert *v = &p->v[i];
        unsigned int scaled_x = (unsigned int)x * width;
        if (wide) {
            int outer_clip = (int)((s64)c[i].c[3] * 4 / 3);
            if (scope != BATTLE_HUD && scope != BATTLE_UI && width == RASTER_WIDTH && c[i].c[0] <= -outer_clip)
                v->x = wide_clip_edge;
            else if (scope != BATTLE_HUD && scope != BATTLE_UI && width == RASTER_WIDTH && c[i].c[0] >= outer_clip)
                v->x = RASTER_WIDE_SPAN - wide_clip_edge;
            else {
                s64 adjusted_x = x * width + (s64)RASTER_WIDE_MARGIN * den;
                v->x = left + (subpixel ? (float)adjusted_x / den : adjusted_x / den);
            }
        } else {
            v->x = (left + scaled_x / den) & 511;
        }
        unsigned int scaled_y = y * height;
        v->y = (top + scaled_y / den) & 255;
        if (subpixel)
            v->y += (float)(scaled_y % den) / den;
        if (projection) {
            projection[i] = (ProjectionPoint){
                v->x + (float)(scaled_x % den) / den,
                v->y + (float)(scaled_y % den) / den,
            };
            fractional |= projection[i].x != v->x || projection[i].y != v->y;
        }
        v->z = z < 0 ? 0 : z > 0xffffff ? 0xffffff : z;
        v->w = 4096.0f / w;
        int r = c[i].rgb[0] >> 12, g = c[i].rgb[1] >> 12, b = c[i].rgb[2] >> 12;
        v->r = r ? 16 * r + 15 : 0;
        v->g = g ? 16 * g + 15 : 0;
        v->b = b ? 16 * b + 15 : 0;
        v->s = c[i].s / 16.0f; v->t = c[i].t / 16.0f;
        if (v->y < p->ymin) p->ymin = v->y;
        if (v->y > p->ymax) p->ymax = v->y;
    }
    /* Front is clockwise on screen, where Y is inverted. */
    if (reversed) area = -area;
    int front = area < 0;
    if (area != 0 && !(poly_attr & (front ? 0x80 : 0x40)))
        return;
    p->n = n;
    p->front = front;
    p->linear_w = linear_w;
    p->attr = poly_attr;
    p->tex_param = tex_param;
    p->pltt_base = pltt_base;
    unsigned int alpha = (poly_attr >> 16) & 31;
    unsigned int fmt = (tex_param >> 26) & 7;
    p->translucent = (alpha && alpha < 31) || fmt == 1 || fmt == 6;
    if (fmt)
        texture_bounds(p, pv, original_count);
    stock_fractional[building] |= fractional;
    (*count)++;
}

typedef struct { const CVert *vertices; int n, reversed; } WidePolygon;

/* Set when a command emitted polygons (scrub_emit_stack). */
static int emitted;

void (*gpu3d_call_apart)(void (*fn)(void *), void *arg);

static void emit_wide_polygon(void *arg);

/* The widened copy is work --screens ds does not do, and this runs on the
 * game context's stack (GX FIFO writes), where game code reads locals it
 * never sets. So it runs apart (gpu3d.h gpu3d_call_apart), its argument is
 * static, and it goes first: the stock pass, the same in both modes, is
 * then the last to write this stack depth. The two lists are independent
 * (emit_polygon_into shares no state between them but an OR). */
static void emit_polygon(const CVert *vertices, int n, int reversed)
{
    emitted = 1;
    if (battle_wide_active()) {
        static WidePolygon w;
        w = (WidePolygon){vertices, n, reversed};
        if (gpu3d_call_apart)
            gpu3d_call_apart(emit_wide_polygon, &w);
        else
            emit_wide_polygon(&w);
    }
    emit_polygon_into(vertices, n, reversed, lists[building], &nlist[building], 0, BATTLE_HUD);
}

static void emit_wide_polygon(void *arg)
{
    const WidePolygon *w = arg;
    const CVert *vertices = w->vertices;
    int n = w->n, reversed = w->reversed;
    BattleGeometry scope = battle_wide_scope();
    if (scope == BATTLE_UI && !battle_wide_keeps_hud())
        return;
    CVert expanded[4];
    if (scope == BATTLE_BACKDROP || scope == BATTLE_OVERLAY) {
        /* The game's fullscreen gradient and fade quads end at the DS
         * edges. Extend their X coverage without changing depth or color. */
        for (int i = 0; i < n; i++) {
            expanded[i] = vertices[i];
            int w = (int)((s64)vertices[i].c[3] * 4 / 3);
            if ((s64)vertices[i].c[0] * 16 <= -15ll * vertices[i].c[3] && vertices[i].c[0] > -w)
                expanded[i].c[0] = -w;
            if ((s64)vertices[i].c[0] * 16 >= 15ll * vertices[i].c[3] && vertices[i].c[0] < w)
                expanded[i].c[0] = w;
        }
        vertices = expanded;
    }
    emit_polygon_into(vertices, n, reversed, wide_lists[building], &nwide[building], 1, scope);
}

/* A room's plain wallpaper (salvaged from the paused widescreen-redesign
 * worktree, 2026-11-30, and generalised): two columns of quads side by
 * side across the DS width, each 128 pixels wide, every quad in the left
 * column with a twin in the right one that is identical but for x. Rows
 * may be split and scrolled to any height (the classroom's diamonds
 * scroll, so its rows are not at 0 and 96). Returns the quad's column, 0
 * or 1, or -1 when it is not a wallpaper quad. */
static int wallpaper_column(const Poly *p)
{
    unsigned int id = (p->attr >> 24) & 63;
    if (p->n != 4 || id < 23 || id > 26 || !(p->tex_param & (7u << 26)))
        return -1;
    const Vert *v = p->v;
    float left = v[0].x;
    int width = RASTER_WIDTH / 2;
    if ((left != RASTER_WIDE_MARGIN && left != RASTER_WIDE_MARGIN + width) ||
        v[1].x != left || v[2].x != left + width || v[3].x != left + width ||
        v[3].y != v[0].y || v[2].y != v[1].y || v[1].y <= v[0].y)
        return -1;
    return left != RASTER_WIDE_MARGIN;
}

/* RIGHT is LEFT one column over: the same pixels, so the wallpaper
 * repeats every 128 pixels across that band. */
static int wallpaper_twins(const Poly *left, const Poly *right)
{
    if (left->attr != right->attr || left->tex_param != right->tex_param || left->pltt_base != right->pltt_base)
        return 0;
    for (int i = 0; i < 4; i++) {
        const Vert *a = &left->v[i], *b = &right->v[i];
        if (b->x != a->x + RASTER_WIDTH / 2 || a->y != b->y || a->z != b->z || a->w != b->w ||
            a->r != b->r || a->g != b->g || a->b != b->b || a->s != b->s || a->t != b->t)
            return 0;
    }
    return 1;
}

void gpu3d_draw_environment(void (*draw)(void))
{
    enum { WALLPAPER_ROWS = 8 };
    int buffer = building;
    int first = nwide[buffer];
    draw();
    if (!battle_wide_active() || buffer != building)
        return;
    /* every wallpaper quad must have its twin, or nothing is extended */
    const Poly *columns[2][WALLPAPER_ROWS];
    int count[2] = {0, 0};
    for (int i = first; i < nwide[buffer]; i++) {
        const Poly *quad = &wide_lists[buffer][i];
        int column = wallpaper_column(quad);
        if (column < 0)
            continue;
        if (count[column] == WALLPAPER_ROWS)
            return;
        columns[column][count[column]++] = quad;
    }
    int rows = count[0];
    if (!rows || count[1] != rows || nwide[buffer] > MAX_POLY - 2 * rows)
        return;
    const Poly *twin[WALLPAPER_ROWS];
    unsigned int taken = 0;
    for (int i = 0; i < rows; i++) {
        twin[i] = NULL;
        for (int j = 0; j < rows && !twin[i]; j++)
            if (!(taken & (1u << j)) && wallpaper_twins(columns[0][i], columns[1][j])) {
                twin[i] = columns[1][j];
                taken |= 1u << j;
            }
        if (!twin[i])
            return;
    }
    /* one more column each side covers the wide margins (43 < 128) */
    for (int i = 0; i < rows; i++)
        for (int side = 0; side < 2; side++) {
            Poly *extension = &wide_lists[buffer][nwide[buffer]++];
            *extension = side ? *twin[i] : *columns[0][i];
            for (int j = 0; j < extension->n; j++)
                extension->v[j].x += (side ? 1 : -1) * RASTER_WIDTH / 2;
        }
}

static void add_vertex(void)
{
    if (prim_type < 0)
        return;
    update_clip();
    transform_tex_vertex();
    CVert v;
    for (int c = 0; c < 4; c++) {
        s64 s = (s64)vtx[0] * clip[c] + (s64)vtx[1] * clip[4 + c] + (s64)vtx[2] * clip[8 + c] + ((s64)clip[12 + c] << 12);
        v.c[c] = (int)(s >> 12);
    }
    for (int c = 0; c < 3; c++)
        v.rgb[c] = (vcolor[c] << 12) | 0xfff;
    v.s = cur_s; v.t = cur_t;
    prim_count++;
    switch (prim_type) {
    case 0: /* triangles */
        strip[nstrip++] = v;
        if (nstrip == 3) { emit_polygon(strip, 3, 0); nstrip = 0; }
        break;
    case 1: /* quads */
        strip[nstrip++] = v;
        if (nstrip == 4) { emit_polygon(strip, 4, 0); nstrip = 0; }
        break;
    case 2: /* triangle strip: each vertex after the second closes one, alternating winding */
        if (nstrip < 2) { strip[nstrip++] = v; break; }
        {
            CVert t[3] = {strip[0], strip[1], v};
            emit_polygon(t, 3, strip_index & 1);
            strip[0] = strip[1]; strip[1] = v;
            strip_index++;
        }
        break;
    case 3: /* quad strip: 0 1 3 2 */
        if (nstrip < 3) { strip[nstrip++] = v; break; }
        {
            CVert q[4] = {strip[0], strip[1], v, strip[2]};
            emit_polygon(q, 4, 0);
            strip[0] = strip[2]; strip[1] = v; nstrip = 2;
        }
        break;
    }
}

/* ---- lighting ---- */

static void light_normal(unsigned int param)
{
    int n[3] = {sext(param, 10), sext(param >> 10, 10), sext(param >> 20, 10)}; /* 1.0.9 */
    if ((tex_param >> 30) == 2) { /* normal source */
        cur_s = (int)(((s64)n[0] * tex[0] + (s64)n[1] * tex[4] + (s64)n[2] * tex[8]) >> 21) + raw_s;
        cur_t = (int)(((s64)n[0] * tex[1] + (s64)n[1] * tex[5] + (s64)n[2] * tex[9]) >> 21) + raw_t;
    }
    int tn[3];
    for (int c = 0; c < 3; c++)
        tn[c] = (int)(((s64)n[0] * vec[c] + (s64)n[1] * vec[4 + c] + (s64)n[2] * vec[8 + c]) >> 12);
    int out[3] = {emission[0], emission[1], emission[2]};
    for (int l = 0; l < 4; l++) {
        if (!(poly_attr & (1u << l)))
            continue;
        float nl = 0, nh = 0;
        for (int c = 0; c < 3; c++) {
            nl += (float)light_vec[l][c] * tn[c];
            nh += (float)(light_vec[l][c] - (c == 2 ? 512 : 0)) / 2.0f * tn[c];
        }
        nl = -nl / (512.0f * 512.0f);
        nh = -nh / (512.0f * 512.0f);
        if (nl < 0) nl = 0;
        if (nh < 0) nh = 0;
        float spec = nh * nh;
        if (spec > 1) spec = 1;
        if (shine_table) spec = shininess[(int)(spec * 127)] / 255.0f;
        for (int c = 0; c < 3; c++) {
            float v = light_col[l][c] * (diffuse[c] * nl + specular[c] * spec + ambient[c]) / 31.0f;
            out[c] += (int)v;
        }
    }
    for (int c = 0; c < 3; c++) {
        int v = out[c] > 31 ? 31 : out[c];
        vcolor[c] = v;
    }
}

/* ---- commands ---- */

static const unsigned char nparams[256] = {
    [0x10] = 1, [0x11] = 0, [0x12] = 1, [0x13] = 1, [0x14] = 1, [0x15] = 0, [0x16] = 16, [0x17] = 12,
    [0x18] = 16, [0x19] = 12, [0x1a] = 9, [0x1b] = 3, [0x1c] = 3,
    [0x20] = 1, [0x21] = 1, [0x22] = 1, [0x23] = 2, [0x24] = 1, [0x25] = 1, [0x26] = 1, [0x27] = 1,
    [0x28] = 1, [0x29] = 1, [0x2a] = 1, [0x2b] = 1,
    [0x30] = 1, [0x31] = 1, [0x32] = 1, [0x33] = 1, [0x34] = 32,
    [0x40] = 1, [0x41] = 0, [0x50] = 1, [0x60] = 1, [0x70] = 3, [0x71] = 2, [0x72] = 1,
};
static int known(unsigned int cmd) { return cmd == 0x11 || cmd == 0x15 || cmd == 0x41 || nparams[cmd]; }

static int pos_result[4], vec_result[3], box_result;

static void box_test(const unsigned int *p)
{
    float b[6] = {(float)sext(p[0], 16), (float)sext(p[0] >> 16, 16), (float)sext(p[1], 16),
                  (float)sext(p[1] >> 16, 16), (float)sext(p[2], 16), (float)sext(p[2] >> 16, 16)};
    update_clip();
    /* the eight corners in clip space; the box is visible unless every corner is outside one plane */
    float c[8][4];
    for (int i = 0; i < 8; i++) {
        float v[3] = {b[0] + ((i & 1) ? b[3] : 0), b[1] + ((i & 2) ? b[4] : 0), b[2] + ((i & 4) ? b[5] : 0)};
        for (int k = 0; k < 4; k++)
            c[i][k] = (v[0] * clip[k] + v[1] * clip[4 + k] + v[2] * clip[8 + k] + clip[12 + k] * 4096.0f) / (4096.0f * 4096.0f);
    }
    box_result = 1;
    for (int plane = 0; plane < 6 && box_result; plane++) {
        int axis = plane >> 1, out = 0;
        float sign = (plane & 1) ? 1.0f : -1.0f;
        for (int i = 0; i < 8; i++)
            out += c[i][3] - sign * c[i][axis] < 0;
        if (out == 8)
            box_result = 0;
    }
}

static void execute(unsigned int cmd, const unsigned int *p)
{
    Mtx m;
    switch (cmd) {
    case 0x10: mtx_mode = p[0] & 3; break;
    case 0x11: /* MTX_PUSH */
        if (mtx_mode == 0) { if (proj_sp < 1) memcpy(proj_stack[0], proj, sizeof(Mtx)); else stack_overflow = 1; proj_sp = (proj_sp + 1) & 1; }
        else if (mtx_mode == 3) { memcpy(tex_stack[0], tex, sizeof(Mtx)); tex_sp = 1; }
        else {
            if (pos_sp >= 31) stack_overflow = 1;
            memcpy(pos_stack[pos_sp & 31], pos, sizeof(Mtx)); memcpy(vec_stack[pos_sp & 31], vec, sizeof(Mtx));
            pos_sp = (pos_sp + 1) & 63;
        }
        break;
    case 0x12: /* MTX_POP */
        if (mtx_mode == 0) { proj_sp = 0; memcpy(proj, proj_stack[0], sizeof(Mtx)); }
        else if (mtx_mode == 3) { tex_sp = 0; memcpy(tex, tex_stack[0], sizeof(Mtx)); }
        else {
            pos_sp = (pos_sp - sext(p[0], 6)) & 63;
            if (pos_sp >= 31) stack_overflow = 1;
            memcpy(pos, pos_stack[pos_sp & 31], sizeof(Mtx)); memcpy(vec, vec_stack[pos_sp & 31], sizeof(Mtx));
        }
        clip_dirty = 1;
        break;
    case 0x13: /* MTX_STORE */
        if (mtx_mode == 0) memcpy(proj_stack[0], proj, sizeof(Mtx));
        else if (mtx_mode == 3) memcpy(tex_stack[0], tex, sizeof(Mtx));
        else { unsigned int i = p[0] & 31; if (i == 31) stack_overflow = 1; memcpy(pos_stack[i], pos, sizeof(Mtx)); memcpy(vec_stack[i], vec, sizeof(Mtx)); }
        break;
    case 0x14: /* MTX_RESTORE */
        if (mtx_mode == 0) memcpy(proj, proj_stack[0], sizeof(Mtx));
        else if (mtx_mode == 3) memcpy(tex, tex_stack[0], sizeof(Mtx));
        else { unsigned int i = p[0] & 31; if (i == 31) stack_overflow = 1; memcpy(pos, pos_stack[i], sizeof(Mtx)); memcpy(vec, vec_stack[i], sizeof(Mtx)); }
        clip_dirty = 1;
        break;
    case 0x15: mtx_identity(m); apply(m, 0, 1); break;
    case 0x16: for (int i = 0; i < 16; i++) m[i] = (int)p[i]; apply(m, 0, 1); break;
    case 0x17: case 0x19:
        mtx_identity(m);
        for (int r = 0; r < 4; r++) for (int c = 0; c < 3; c++) m[r * 4 + c] = (int)p[r * 3 + c];
        apply(m, cmd == 0x19, 1);
        break;
    case 0x18: for (int i = 0; i < 16; i++) m[i] = (int)p[i]; apply(m, 1, 1); break;
    case 0x1a:
        mtx_identity(m);
        for (int r = 0; r < 3; r++) for (int c = 0; c < 3; c++) m[r * 4 + c] = (int)p[r * 3 + c];
        apply(m, 1, 1);
        break;
    case 0x1b: /* MTX_SCALE: not the vector matrix */
        mtx_identity(m); m[0] = (int)p[0]; m[5] = (int)p[1]; m[10] = (int)p[2];
        apply(m, 1, 0);
        break;
    case 0x1c:
        mtx_identity(m); m[12] = (int)p[0]; m[13] = (int)p[1]; m[14] = (int)p[2];
        apply(m, 1, 1);
        break;
    case 0x20:
        for (int c = 0; c < 3; c++) vcolor[c] = (p[0] >> (5 * c)) & 31;
        break;
    case 0x21: light_normal(p[0]); break;
    case 0x22:
        raw_s = sext(p[0], 16); raw_t = sext(p[0] >> 16, 16);
        if ((tex_param >> 30) == 1) {
            cur_s = (int)(((s64)raw_s * tex[0] + (s64)raw_t * tex[4] + tex[8] + tex[12]) >> 12);
            cur_t = (int)(((s64)raw_s * tex[1] + (s64)raw_t * tex[5] + tex[9] + tex[13]) >> 12);
        } else { cur_s = raw_s; cur_t = raw_t; }
        break;
    case 0x23: vtx[0] = sext(p[0], 16); vtx[1] = sext(p[0] >> 16, 16); vtx[2] = sext(p[1], 16); add_vertex(); break;
    case 0x24: vtx[0] = sext(p[0], 10) << 6; vtx[1] = sext(p[0] >> 10, 10) << 6; vtx[2] = sext(p[0] >> 20, 10) << 6; add_vertex(); break;
    case 0x25: vtx[0] = sext(p[0], 16); vtx[1] = sext(p[0] >> 16, 16); add_vertex(); break;
    case 0x26: vtx[0] = sext(p[0], 16); vtx[2] = sext(p[0] >> 16, 16); add_vertex(); break;
    case 0x27: vtx[1] = sext(p[0], 16); vtx[2] = sext(p[0] >> 16, 16); add_vertex(); break;
    case 0x28: vtx[0] += sext(p[0], 10); vtx[1] += sext(p[0] >> 10, 10); vtx[2] += sext(p[0] >> 20, 10); add_vertex(); break;
    case 0x29: poly_attr_pending = p[0]; break;
    case 0x2a: tex_param = p[0]; break;
    case 0x2b: pltt_base = p[0] & 0x1fff; break;
    case 0x30:
        for (int c = 0; c < 3; c++) { diffuse[c] = (p[0] >> (5 * c)) & 31; ambient[c] = (p[0] >> (16 + 5 * c)) & 31; }
        set_vtx_color = (p[0] >> 15) & 1;
        if (set_vtx_color) for (int c = 0; c < 3; c++) vcolor[c] = diffuse[c];
        break;
    case 0x31:
        for (int c = 0; c < 3; c++) { specular[c] = (p[0] >> (5 * c)) & 31; emission[c] = (p[0] >> (16 + 5 * c)) & 31; }
        shine_table = (p[0] >> 15) & 1;
        break;
    case 0x32: {
        int l = p[0] >> 30, n[3] = {sext(p[0], 10), sext(p[0] >> 10, 10), sext(p[0] >> 20, 10)};
        for (int c = 0; c < 3; c++)
            light_vec[l][c] = (int)(((s64)n[0] * vec[c] + (s64)n[1] * vec[4 + c] + (s64)n[2] * vec[8 + c]) >> 12);
        break;
    }
    case 0x33: for (int c = 0; c < 3; c++) light_col[p[0] >> 30][c] = (p[0] >> (5 * c)) & 31; break;
    case 0x34: for (int i = 0; i < 32; i++) for (int k = 0; k < 4; k++) shininess[i * 4 + k] = (p[i] >> (8 * k)) & 255; break;
    case 0x40:
        prim_type = p[0] & 3; nstrip = 0; strip_index = 0; prim_count = 0;
        poly_attr = poly_attr_pending;
        break;
    case 0x41: break; /* END_VTXS: no effect */
    case 0x50: /* SWAP_BUFFERS: rendered at the next VBlank */
        swap_pending = 1;
        swap_param = p[0];
        break;
    case 0x60: viewport = p[0]; break;
    case 0x70: box_test(p); break;
    case 0x71:
        vtx[0] = sext(p[0], 16); vtx[1] = sext(p[0] >> 16, 16); vtx[2] = sext(p[1], 16);
        update_clip();
        for (int c = 0; c < 4; c++)
            pos_result[c] = (int)(((s64)vtx[0] * clip[c] + (s64)vtx[1] * clip[4 + c] + (s64)vtx[2] * clip[8 + c] + ((s64)clip[12 + c] << 12)) >> 12);
        break;
    case 0x72: {
        int n[3] = {sext(p[0], 10), sext(p[0] >> 10, 10), sext(p[0] >> 20, 10)};
        for (int c = 0; c < 3; c++)
            vec_result[c] = sext((unsigned int)(((s64)n[0] * vec[c] + (s64)n[1] * vec[4 + c] + (s64)n[2] * vec[8 + c]) >> 12), 16);
        break;
    }
    }
}

/* ---- the FIFO and the ports ---- */

static unsigned int fifo_cmds, fifo_ncmds, fifo_params[32], fifo_nparams;

static void next_command(void)
{
    /* skip zero commands (NOPs) and run those taking no parameters */
    while (fifo_ncmds) {
        unsigned int cmd = fifo_cmds & 255;
        if (cmd && known(cmd) && nparams[cmd])
            return;
        if (cmd && known(cmd))
            execute(cmd, fifo_params);
        fifo_cmds >>= 8;
        fifo_ncmds--;
        if (!fifo_cmds)
            fifo_ncmds = 0; /* the rest of the word is NOPs */
    }
}

/* Polygon emission runs on the calling game context's stack, deeper than
 * any other command, and leaves different bytes per run mode (which lists
 * are built, from which call). Game code reads locals it never sets
 * (UiWindow_StartChoiceRequest's choiceRow.a), so after such a command the
 * region its frames used (clip_poly's buffers and the frames above them,
 * under 3 KB) is zeroed: the game then sees the same bytes in every mode. */
static __attribute__((noinline)) void scrub_emit_stack(void)
{
    unsigned char below[6144];
    memset(below, 0, sizeof below);
    __asm__ volatile("" : : "r"(below) : "memory");
}

static void execute_scrubbed(unsigned int cmd, const unsigned int *params)
{
    execute(cmd, params);
    if (emitted) {
        emitted = 0;
        scrub_emit_stack();
    }
}

void gpu3d_fifo(unsigned int word)
{
    if (!fifo_ncmds) {
        fifo_cmds = word;
        fifo_ncmds = 4;
        fifo_nparams = 0;
        next_command();
        return;
    }
    unsigned int cmd = fifo_cmds & 255;
    fifo_params[fifo_nparams++] = word;
    if (fifo_nparams == nparams[cmd]) {
        execute_scrubbed(cmd, fifo_params);
        fifo_nparams = 0;
        fifo_cmds >>= 8;
        fifo_ncmds--;
        if (!fifo_cmds)
            fifo_ncmds = 0;
        next_command();
    }
}

static unsigned int port_params[32], port_n, port_cmd;

void gpu3d_port(unsigned int offset, unsigned int value)
{
    unsigned int cmd = 0x10 + offset / 4;
    if (!known(cmd))
        return;
    if (cmd != port_cmd)
        port_n = 0;
    port_cmd = cmd;
    port_params[port_n++] = value;
    if (port_n >= nparams[cmd] || !nparams[cmd]) {
        execute_scrubbed(cmd, port_params);
        port_n = 0;
    }
}

int gpu3d_read(unsigned int o, unsigned int *value)
{
    if (o >= 0x640 && o < 0x680) {
        update_clip();
        *value = (unsigned int)clip[(o - 0x640) / 4];
        return 1;
    }
    if (o >= 0x680 && o < 0x6a4) {
        unsigned int i = (o - 0x680) / 4;
        *value = (unsigned int)vec[(i / 3) * 4 + i % 3];
        return 1;
    }
    if (o >= 0x620 && o < 0x630) { *value = (unsigned int)pos_result[(o - 0x620) / 4]; return 1; }
    if (o >= 0x630 && o < 0x636) {
        unsigned int i = (o - 0x630) / 2;
        *value = (unsigned int)(vec_result[i] & 0xffff) | (i + 1 < 3 ? (unsigned int)(vec_result[i + 1] & 0xffff) << 16 : 0);
        return 1;
    }
    if (o == 0x600) {
        /* GXSTAT: tests done, box result, stack levels, FIFO empty and under half */
        *value = (IO32(0x600) & 0xc0000000u) | (unsigned)box_result << 1 | (unsigned)(pos_sp & 31) << 8 |
                 (unsigned)(proj_sp & 1) << 13 | (unsigned)stack_overflow << 15 | 0x06000000u;
        return 1;
    }
    if (o == 0x604) {
        *value = (unsigned int)nlist[building] | 0u << 16;
        return 1;
    }
    return 0;
}

/* ---- the rasterizer ---- */

typedef struct {
    float depth;
    unsigned int color;
    unsigned short flags;  /* opaque ID in the low six bits */
    unsigned char alpha, translucent_id, coverage;
} Pixel;

static Pixel upper_pixels[192][256], lower_pixels[192][256];
static unsigned char shadow_stencil[192][256], last_shadow_mask[192];
enum {
    PIXEL_FOG = 1u << 6, PIXEL_EDGE = 1u << 7, PIXEL_BACK_FACE = 1u << 8,
    NO_TRANSLUCENT_ID = 0xff,
};

static unsigned int texel(const Poly *p, float s, float t, int *alpha)
{
    unsigned int tp = p->tex_param, fmt = (tp >> 26) & 7;
    int w = 8 << ((tp >> 20) & 7), h = 8 << ((tp >> 23) & 7);
    int x = (int)floorf(s), y = (int)floorf(t);
    for (int axis = 0; axis < 2; axis++) {
        int *c = axis ? &y : &x, n = axis ? h : w;
        int repeat = (tp >> (16 + axis)) & 1, flip = (tp >> (18 + axis)) & 1;
        if (repeat) {
            if (flip) { int period = *c & (2 * n - 1); *c = period >= n ? 2 * n - 1 - period : period; }
            else *c &= n - 1;
        } else if (*c < 0) *c = 0;
        else if (*c >= n) *c = n - 1;
    }
    unsigned int addr = (tp & 0xffff) * 8;
    /* the texture slots (banks mapped as textures) and palette slots */
    unsigned char *slots[4] = {0, 0, 0, 0};
    for (int b = 0; b < VRAM_BANKS; b++) {
        VramPlace pl = vram_place(b);
        if (pl.use == VRAM_TEXTURE && pl.slot < 4) slots[pl.slot] = vram_bank(b);
    }
#define TEX8(a) (slots[((a) >> 17) & 3] ? slots[((a) >> 17) & 3][(a) & 0x1ffff] : 0)
    unsigned int pal_base = p->pltt_base * (fmt == 2 ? 8 : 16);
    unsigned int index = 0, c;
    int transparent0 = (tp >> 29) & 1;
    *alpha = 31;
    switch (fmt) {
    case 0: return 0x8000;
    case 1: { unsigned int v = TEX8(addr + y * w + x); index = v & 31; int a3 = v >> 5; *alpha = a3 * 4 + a3 / 2; break; }
    case 2: index = (TEX8(addr + (y * w + x) / 4) >> ((x & 3) * 2)) & 3; if (!index && transparent0) *alpha = 0; break;
    case 3: index = (TEX8(addr + (y * w + x) / 2) >> ((x & 1) * 4)) & 15; if (!index && transparent0) *alpha = 0; break;
    case 4: index = TEX8(addr + y * w + x); if (!index && transparent0) *alpha = 0; break;
    case 5: { /* 4x4 compressed */
        unsigned int block = addr + ((y >> 2) * (w >> 2) + (x >> 2)) * 4;
        unsigned int bits = (TEX8(block + (y & 3)) >> ((x & 3) * 2)) & 3;
        unsigned int slot = (block >> 17) & 3;
        unsigned int ia = 0x20000 + (slot == 2 ? 0x10000 : 0) + ((block & 0x1ffff) >> 1);
        unsigned int info = TEX8(ia) | TEX8(ia + 1) << 8;
        unsigned int pa = (info & 0x3fff) * 4, mode = info >> 14;
        unsigned int c0, c1;
        extern unsigned int gpu3d_palette(unsigned int a);
        c0 = gpu3d_palette(pal_base + pa);
        c1 = gpu3d_palette(pal_base + pa + 2);
        switch (bits) {
        case 0: return 0x8000 | c0;
        case 1: return 0x8000 | c1;
        case 2:
            if (mode == 0 || mode == 2) return 0x8000 | gpu3d_palette(pal_base + pa + 4);
            if (mode == 1) { unsigned int o = 0; for (int k = 0; k < 15; k += 5) o |= ((((c0 >> k) & 31) + ((c1 >> k) & 31)) / 2) << k; return 0x8000 | o; }
            { unsigned int o = 0; for (int k = 0; k < 15; k += 5) o |= ((((c0 >> k) & 31) * 5 + ((c1 >> k) & 31) * 3) / 8) << k; return 0x8000 | o; }
        default:
            if (mode == 2) return 0x8000 | gpu3d_palette(pal_base + pa + 6);
            if (mode == 3) { unsigned int o = 0; for (int k = 0; k < 15; k += 5) o |= ((((c0 >> k) & 31) * 3 + ((c1 >> k) & 31) * 5) / 8) << k; return 0x8000 | o; }
            *alpha = 0;
            return 0;
        }
    }
    case 6: { unsigned int v = TEX8(addr + y * w + x); index = v & 7; *alpha = v >> 3; break; }
    case 7: c = TEX8(addr + (y * w + x) * 2) | TEX8(addr + (y * w + x) * 2 + 1) << 8; *alpha = (c & 0x8000) ? 31 : 0; return c;
    }
#undef TEX8
    extern unsigned int gpu3d_palette(unsigned int a);
    return 0x8000 | gpu3d_palette(pal_base + index * 2);
}

unsigned int gpu3d_palette(unsigned int a)
{
    for (int b = 0; b < VRAM_BANKS; b++) {
        VramPlace pl = vram_place(b);
        if (pl.use != VRAM_TEXPAL)
            continue;
        unsigned int lo = pl.slot * 0x4000, n = (unsigned int)vram_bank_size(b);
        if (a >= lo && a + 1 < lo + n)
            return (vram_bank(b)[a - lo] | vram_bank(b)[a - lo + 1] << 8) & 0x7fff;
    }
    return 0;
}

typedef RasterRegisters RenderRegisters;

static RenderRegisters last_render;
static int have_rendered;

static void read_render_registers(RenderRegisters *r)
{
    memset(r, 0, sizeof *r);
    r->control = IO16(0x60) & 0x0fff;
    r->clear_color = IO32(0x350);
    r->clear_depth = ((IO16(0x354) & 0x7fff) << 9) | 0x1ff;
    r->alpha_ref = IO16(0x340) & 31;
    r->fog_color = IO32(0x358);
    r->fog_offset = (IO16(0x35c) & 0x7fff) << 9;
    for (int i = 0; i < 32; i++) {
        r->fog_density[i + 1] = IO8(0x360 + i) & 0x7f;
        r->toon[i] = IO16(0x380 + 2 * i);
    }
    for (int i = 0; i < 8; i++)
        r->edge_colors[i] = IO16(0x330 + 2 * i);
    r->fog_density[0] = r->fog_density[1];
    r->fog_density[33] = r->fog_density[32];
}

static unsigned int expand_rgb555(unsigned int color)
{
    unsigned int rgb = 0;
    for (int k = 0; k < 3; k++) {
        unsigned int v = (color >> (5 * k)) & 31;
        rgb |= (v ? 2 * v + 1 : 0) << (6 * k);
    }
    return rgb;
}

/* A boundary pixel has a cardinal neighbor outside the whole polygon.
 * Testing its perimeter keeps internal fan triangles from making edges. */
static int on_polygon_edge(const Poly *p, float x, float y, float orientation)
{
    for (int i = 0; i < p->n; i++) {
        const Vert *a = &p->v[i], *b = &p->v[(i + 1) % p->n];
        float dx = b->x - a->x, dy = b->y - a->y;
        float distance = orientation * (dx * (y - a->y) - dy * (x - a->x));
        if (distance < fmaxf(fabsf(dx), fabsf(dy)))
            return 1;
    }
    return 0;
}

static unsigned int mix_rgb(unsigned int a, unsigned int b, unsigned int weight, unsigned int shift)
{
    unsigned int out = 0, other = (1u << shift) - weight;
    for (int k = 0; k < 18; k += 6)
        out |= ((((a >> k) & 63) * weight + ((b >> k) & 63) * other) >> shift) << k;
    return out;
}

static void apply_edge_colors(const RenderRegisters *r)
{
    if (!(r->control & 0x20))
        return;
    static const int neighbors[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    unsigned int clear_id = (r->clear_color >> 24) & 63;
    for (int y = 0; y < 192; y++) {
        for (int x = 0; x < 256; x++) {
            Pixel *pixel = &upper_pixels[y][x];
            if (!(pixel->flags & PIXEL_EDGE))
                continue;
            unsigned int id = pixel->flags & 63;
            for (int i = 0; i < 4; i++) {
                int nx = x + neighbors[i][0], ny = y + neighbors[i][1];
                int inside = nx >= 0 && nx < 256 && ny >= 0 && ny < 192;
                const Pixel *other = inside ? &upper_pixels[ny][nx] : NULL;
                unsigned int other_id = other ? other->flags & 63 : clear_id;
                float other_depth = other ? other->depth : (float)r->clear_depth;
                if (other_id != id && other_depth > pixel->depth) {
                    pixel->color = expand_rgb555(r->edge_colors[id >> 3]);
                    pixel->coverage = 16;
                    break;
                }
            }
        }
    }
}

static void fog_pixel(Pixel *pixel, const RenderRegisters *r, unsigned int color, unsigned int alpha)
{
    if (!(pixel->flags & PIXEL_FOG))
        return;
    unsigned int z = (unsigned int)pixel->depth, shift = (r->control >> 8) & 15;
    /* The DS wraps the shifted difference at 32 bits. */
    unsigned int scaled = z < r->fog_offset ? 0 : ((z - r->fog_offset) >> 2) << shift;
    unsigned int index = scaled >> 17, fraction = scaled & 0x1ffff;
    if (index >= 32) {
        index = 32;
        fraction = 0;
    }
    unsigned int density = (r->fog_density[index] * (0x20000 - fraction) +
                            r->fog_density[index + 1] * fraction) >> 17;
    if (density == 127)
        density = 128;
    pixel->alpha = (unsigned char)((alpha * density + pixel->alpha * (128 - density)) >> 7);
    if (!(r->control & 0x40))
        pixel->color = mix_rgb(color, pixel->color, density, 7);
}

static void resolve_pixels(const RenderRegisters *r)
{
    int fog = r->control & 0x80, aa = r->control & 0x10;
    unsigned int fog_color = expand_rgb555(r->fog_color);
    unsigned int fog_alpha = (r->fog_color >> 16) & 31;
    for (int y = 0; y < 192; y++) {
        for (int x = 0; x < 256; x++) {
            Pixel *pixel = &upper_pixels[y][x];
            if (fog)
                fog_pixel(pixel, r, fog_color, fog_alpha);
            unsigned int color = pixel->color, alpha = pixel->alpha;
            if (aa && (pixel->flags & PIXEL_EDGE) && pixel->coverage < 31) {
                Pixel *lower = &lower_pixels[y][x];
                if (fog)
                    fog_pixel(lower, r, fog_color, fog_alpha);
                if (!pixel->coverage) {
                    color = lower->color;
                    alpha = lower->alpha;
                } else {
                    unsigned int weight = pixel->coverage + 1;
                    if (lower->alpha)
                        color = mix_rgb(color, lower->color, weight, 5);
                    alpha = (alpha * weight + lower->alpha * (32 - weight)) >> 5;
                }
            }
            gpu3d_color[y][x] = color;
            gpu3d_alpha[y][x] = (unsigned char)alpha;
        }
    }
}

static int passes_depth(const Pixel *pixel, float z, int equal, float range, int front)
{
    if (equal)
        return fabsf(z - pixel->depth) <= range;
    return z < pixel->depth ||
           (z == pixel->depth && front && (pixel->flags & PIXEL_BACK_FACE) &&
            pixel->translucent_id == NO_TRANSLUCENT_ID);
}

static void paint_translucent(Pixel *dst, const Poly *p, unsigned int id, unsigned int color,
                              unsigned int alpha, float z, int shadow, int blend_on)
{
    if (dst->translucent_id == id ||
        (shadow && dst->translucent_id == NO_TRANSLUCENT_ID && (dst->flags & 63) == id))
        return;
    if (dst->alpha && blend_on)
        color = mix_rgb(color, dst->color, alpha + 1, 5);
    dst->color = color;
    if (alpha > dst->alpha)
        dst->alpha = (unsigned char)alpha;
    if (!(p->attr & 0x8000))
        dst->flags &= ~PIXEL_FOG;
    if (p->attr & (1u << 11))
        dst->depth = z;
    dst->translucent_id = (unsigned char)id;
}

typedef struct {
    float x, y, bias, radius; /* inward half-plane and its span over one pixel */
} RasterEdge;

typedef struct { float x, y; } RasterPoint;

/* Quantize the polygon's area inside a pixel to 32 steps. Partial pixels
 * are shaded at their covered centroid, even when the center is outside. */
static unsigned int pixel_coverage(const RasterEdge *edges, int count, float *x, float *y)
{
    float distance[MAX_VERT];
    int partial = 0;
    for (int i = 0; i < count; i++) {
        const RasterEdge *e = &edges[i];
        distance[i] = e->x * *x + e->y * *y + e->bias;
        if (distance[i] <= -e->radius && e->radius > 0)
            return 0;
        if (distance[i] < e->radius)
            partial = 1;
    }
    if (!partial)
        return 32;

    RasterPoint points[2][MAX_VERT + 4] = {{
        {-0.5f, -0.5f}, {0.5f, -0.5f}, {0.5f, 0.5f}, {-0.5f, 0.5f},
    }};
    int n = 4, current = 0;
    for (int i = 0; i < count; i++) {
        const RasterEdge *e = &edges[i];
        if (distance[i] >= e->radius)
            continue;
        const RasterPoint *src = points[current];
        RasterPoint *dst = points[current ^ 1];
        RasterPoint previous = src[n - 1];
        float before = e->x * previous.x + e->y * previous.y + distance[i];
        int next = 0;
        for (int j = 0; j < n; j++) {
            RasterPoint point = src[j];
            float after = e->x * point.x + e->y * point.y + distance[i];
            if ((before < 0) != (after < 0) && before != 0 && after != 0) {
                float t = before / (before - after);
                dst[next++] = (RasterPoint){
                    previous.x + (point.x - previous.x) * t,
                    previous.y + (point.y - previous.y) * t,
                };
            }
            if (after >= 0)
                dst[next++] = point;
            previous = point;
            before = after;
        }
        if (next < 3)
            return 0;
        n = next;
        current ^= 1;
    }

    float area = 0, center_x = 0, center_y = 0;
    const RasterPoint *poly = points[current];
    for (int i = 0; i < n; i++) {
        const RasterPoint *a = &poly[i], *b = &poly[(i + 1) % n];
        float cross = a->x * b->y - b->x * a->y;
        area += cross;
        center_x += (a->x + b->x) * cross;
        center_y += (a->y + b->y) * cross;
    }
    unsigned int covered = area > 0 ? (unsigned int)(area * 16 + 0.5f) : 0;
    if (!covered)
        return 0;
    *x += center_x / (3 * area);
    *y += center_y / (3 * area);
    return covered > 32 ? 32 : covered;
}

typedef struct {
    const Vert *b, *c;
    float inverse_area;
} RasterTriangle;

static int texture_rectangle(const Poly *p, float left, float right, const Vert **corners)
{
    if (p->n != 4 || !p->linear_w)
        return 0;
    unsigned int found = 0;
    for (int i = 0; i < 4; i++) {
        const Vert *v = &p->v[i];
        if ((v->x != left && v->x != right) || (v->y != p->ymin && v->y != p->ymax))
            return 0;
        unsigned int corner = (v->x == right) | ((v->y == p->ymax) << 1);
        corners[corner] = v;
        found |= 1u << corner;
    }
    return found == 15;
}

static int interpolate_fixed(int a, int b, int step, int span)
{
    /* Start with the smaller endpoint so integer division rounds down. */
    if (a <= b)
        return a + (int)(((s64)b - a) * step / span);
    return b + (int)(((s64)a - b) * (span - step) / span);
}

static int w_buffer_now;

static void draw(const Poly *p, const RenderRegisters *reg)
{
    unsigned int alpha_poly = (p->attr >> 16) & 31, mode = (p->attr >> 4) & 3;
    unsigned int id = (p->attr >> 24) & 63;
    int wire = alpha_poly == 0;
    if (wire) alpha_poly = 31;
    int shadow_mask = mode == 3 && id == 0;
    int shadow = mode == 3 && id != 0;
    int textured = (reg->control & 1) && ((p->tex_param >> 26) & 7);
    int highlight = (reg->control >> 1) & 1;
    int alpha_test = (reg->control >> 2) & 1, blend_on = (reg->control >> 3) & 1;
    int equal = (p->attr >> 14) & 1, aa = reg->control & 0x10;
    float equal_range = w_buffer_now ? 0xff : 0x200;
    RasterTriangle triangles[MAX_VERT - 2];
    int ntriangles = 0;
    const Vert *a = &p->v[0];
    for (int i = 1; i + 1 < p->n; i++) {
        const Vert *b = &p->v[i], *c = &p->v[i + 1];
        float area = (b->x - a->x) * (c->y - a->y) - (c->x - a->x) * (b->y - a->y);
        if (area != 0)
            triangles[ntriangles++] = (RasterTriangle){b, c, 1.0f / area};
    }
    if (!ntriangles)
        return;
    float orientation = triangles[0].inverse_area > 0 ? 1.0f : -1.0f;
    float min_x = a->x, max_x = a->x;
    RasterEdge edges[MAX_VERT];
    int measure_coverage = aa;
    for (int i = 0; i < p->n; i++) {
        const Vert *v = &p->v[i], *next = &p->v[(i + 1) % p->n];
        min_x = fminf(min_x, v->x);
        max_x = fmaxf(max_x, v->x);
        if (aa) {
            float dx = next->x - v->x, dy = next->y - v->y;
            float ex = -orientation * dy, ey = orientation * dx;
            edges[i] = (RasterEdge){ex, ey, -(ex * v->x + ey * v->y), (fabsf(ex) + fabsf(ey)) * 0.5f};
            const Vert *after = &p->v[(i + 2) % p->n];
            /* A folded quad still uses its triangle fan for coverage. */
            if (ex * (after->x - v->x) + ey * (after->y - v->y) < 0)
                measure_coverage = 0;
        }
    }
    int x0 = (int)fmaxf(0, floorf(min_x)), x1 = (int)fminf(256, ceilf(max_x));
    int y0 = (int)fmaxf(0, floorf(p->ymin)), y1 = (int)fminf(192, ceilf(p->ymax));
    const Vert *corners[4];
    int rect = textured && texture_rectangle(p, (int)min_x, (int)max_x, corners);
    for (int y = y0; y < y1; y++) {
        if (shadow_mask && !last_shadow_mask[y])
            memset(shadow_stencil[y], 0, sizeof shadow_stencil[y]);
        last_shadow_mask[y] = (unsigned char)shadow_mask;
        if (shadow_mask && alpha_test && alpha_poly <= reg->alpha_ref)
            continue;
        int sl = 0, sr = 0, tl = 0, tr = 0;
        if (rect) {
            /* Orthographic rectangles fetch at integer screen positions.
             * Each vertical edge first interpolates in 12.4 texel units. */
            int row = y - (int)p->ymin, height = (int)(p->ymax - p->ymin);
            sl = interpolate_fixed((int)(corners[0]->s * 16), (int)(corners[2]->s * 16), row, height);
            sr = interpolate_fixed((int)(corners[1]->s * 16), (int)(corners[3]->s * 16), row, height);
            tl = interpolate_fixed((int)(corners[0]->t * 16), (int)(corners[2]->t * 16), row, height);
            tr = interpolate_fixed((int)(corners[1]->t * 16), (int)(corners[3]->t * 16), row, height);
        }
        for (int x = x0; x < x1; x++) {
            float px = x + 0.5f, py = y + 0.5f;
            unsigned int covered = measure_coverage ? pixel_coverage(edges, p->n, &px, &py) : 32;
            if (!covered || (wire && covered == 32 && !on_polygon_edge(p, px, py, orientation)))
                continue;
            float wa, wb, wc;
            int i;
            for (i = 0; i < ntriangles; i++) {
                const RasterTriangle *triangle = &triangles[i];
                const Vert *b = triangle->b, *c = triangle->c;
                wa = ((b->x - px) * (c->y - py) - (c->x - px) * (b->y - py)) * triangle->inverse_area;
                wb = ((c->x - px) * (a->y - py) - (a->x - px) * (c->y - py)) * triangle->inverse_area;
                wc = 1 - wa - wb;
                if (wa >= 0 && wb >= 0 && wc >= 0)
                    break;
            }
            if (i == ntriangles)
                continue;
            const Vert *b = triangles[i].b, *c = triangles[i].c;
            unsigned int targets = shadow ? shadow_stencil[y][x] : 3;
            if (!targets)
                continue;
            float iw = wa * a->w + wb * b->w + wc * c->w;
            float z = w_buffer_now ? fminf(0xffffff, 4096.0f / iw)
                                   : a->z + wb * (b->z - a->z) + wc * (c->z - a->z);
            Pixel *upper = &upper_pixels[y][x], *lower = &lower_pixels[y][x], *dst = upper;
            int has_lower = aa && (upper->flags & PIXEL_EDGE);
            int upper_passed = passes_depth(upper, z, equal, equal_range, p->front);
            if (shadow_mask) {
                if (!upper_passed)
                    shadow_stencil[y][x] = 1;
                if (has_lower && !passes_depth(lower, z, equal, equal_range, p->front))
                    shadow_stencil[y][x] |= 2;
                continue;
            }
            if (!(targets & 1) || !upper_passed) {
                if (!(targets & 2) || !has_lower || !passes_depth(lower, z, equal, equal_range, p->front))
                    continue;
                dst = lower;
            }
            float k_b = wb * b->w / iw, k_c = wc * c->w / iw;
            int vr = (int)(a->r + k_b * (b->r - a->r) + k_c * (c->r - a->r)) >> 3;
            int vg = (int)(a->g + k_b * (b->g - a->g) + k_c * (c->g - a->g)) >> 3;
            int vb = (int)(a->b + k_b * (b->b - a->b) + k_c * (c->b - a->b)) >> 3;
            int r = vr, g = vg, bl = vb, al = (int)alpha_poly;
            if (!textured && mode == 2) { /* toon: the toon colour; highlight: grey vertex red plus it */
                unsigned int tc = reg->toon[vr >> 1];
                int cr = (tc & 31) * 2, cg = ((tc >> 5) & 31) * 2, cb = ((tc >> 10) & 31) * 2;
                if (highlight) { r = vr + cr; g = vr + cg; bl = vr + cb; }
                else { r = cr ? cr + 1 : 0; g = cg ? cg + 1 : 0; bl = cb ? cb + 1 : 0; }
                if (r > 63) r = 63;
                if (g > 63) g = 63;
                if (bl > 63) bl = 63;
            }
            if (textured) {
                int ta;
                float s, t;
                if (rect) {
                    int column = x - (int)min_x, width = (int)(max_x - min_x);
                    s = interpolate_fixed(sl, sr, column, width) / 16.0f;
                    t = interpolate_fixed(tl, tr, column, width) / 16.0f;
                } else {
                    s = a->s + k_b * (b->s - a->s) + k_c * (c->s - a->s);
                    t = a->t + k_b * (b->t - a->t) + k_c * (c->t - a->t);
                }
                unsigned int tex = texel(p, s, t, &ta);
                unsigned int rgb = expand_rgb555(tex);
                int tr = rgb & 63, tg = (rgb >> 6) & 63, tb = (rgb >> 12) & 63;
                if (mode & 1) { /* decal, including shadow polygons */
                    if (ta == 31) {
                        r = tr; g = tg; bl = tb;
                    } else if (ta != 0) {
                        r = (tr * ta + vr * (31 - ta)) >> 5;
                        g = (tg * ta + vg * (31 - ta)) >> 5;
                        bl = (tb * ta + vb * (31 - ta)) >> 5;
                    }
                } else {        /* modulate; toon modulates by the toon colour; highlight adds it */
                    int hr = 0, hg = 0, hb = 0;
                    if (mode == 2) {
                        unsigned int tc = reg->toon[vr >> 1];
                        int cr = (tc & 31) * 2, cg = ((tc >> 5) & 31) * 2, cb = ((tc >> 10) & 31) * 2;
                        if (highlight) { hr = cr; hg = cg; hb = cb; vg = vb = vr; } /* grey by the vertex red */
                        else { vr = cr ? cr + 1 : 0; vg = cg ? cg + 1 : 0; vb = cb ? cb + 1 : 0; }
                    }
                    r = (((tr + 1) * (vr + 1) - 1) >> 6) + hr; g = (((tg + 1) * (vg + 1) - 1) >> 6) + hg;
                    bl = (((tb + 1) * (vb + 1) - 1) >> 6) + hb;
                    if (r > 63) r = 63;
                    if (g > 63) g = 63;
                    if (bl > 63) bl = 63;
                    al = ((ta + 1) * ((int)alpha_poly + 1) - 1) >> 5;
                }
            }
            if (al == 0)
                continue;
            if (alpha_test && (unsigned int)al <= reg->alpha_ref)
                continue;
            unsigned int c6 = (unsigned)r | (unsigned)g << 6 | (unsigned)bl << 12;
            if (al == 31) {
                unsigned int flags = id;
                if (!p->front)
                    flags |= PIXEL_BACK_FACE;
                if (p->attr & 0x8000)
                    flags |= PIXEL_FOG;
                if ((reg->control & 0x30) && (covered < 32 || on_polygon_edge(p, px, py, orientation)))
                    flags |= PIXEL_EDGE;
                if (dst == upper && aa && (flags & PIXEL_EDGE))
                    *lower = *upper;
                *dst = (Pixel){z, c6, (unsigned short)flags, 31, NO_TRANSLUCENT_ID, (unsigned char)(covered - 1)};
            } else {
                paint_translucent(dst, p, id, c6, (unsigned int)al, z, shadow, blend_on);
                if (dst == upper && has_lower && (targets & 2))
                    paint_translucent(lower, p, id, c6, (unsigned int)al, z, shadow, blend_on);
            }
        }
    }
}

static int by_y(const void *a, const void *b)
{
    const Poly *p = *(const Poly *const *)a, *q = *(const Poly *const *)b;
    if (p->ymax != q->ymax) return p->ymax < q->ymax ? -1 : 1;
    if (p->ymin != q->ymin) return p->ymin < q->ymin ? -1 : 1;
    return (p > q) - (p < q);
}

static RasterInput raster_input, wide_input, scaled_input;
static const Poly *stock_order[MAX_POLY];
static int stock_list;
static int raster_enabled;
static unsigned int raster_serial;

void gpu3d_record_raster(int enabled)
{
    raster_enabled = enabled;
}

void gpu3d_set_wide_scale(unsigned int scale)
{
    wide_clip_edge = (float)raster_wide_crop(scale) / scale;
}

const RasterInput *gpu3d_raster_input(void)
{
    return raster_enabled && raster_input.serial ? &raster_input : NULL;
}

const RasterInput *gpu3d_wide_input(void)
{
    return raster_enabled && wide_input.serial && wide_input.serial == raster_input.serial ? &wide_input : NULL;
}

typedef struct { int left, top, right, bottom; } RasterBounds;

static RasterBounds raster_bounds(const Poly *p, int width)
{
    const Vert *a = &p->v[0];
    float left = a->x, right = a->x;
    int area = 0;
    for (int i = 1; i < p->n; i++) {
        const Vert *b = &p->v[i], *c = &p->v[i + 1 < p->n ? i + 1 : 0];
        area |= ((b->x - a->x) * (c->y - a->y) - (c->x - a->x) * (b->y - a->y)) != 0;
        left = fminf(left, b->x);
        right = fmaxf(right, b->x);
    }
    if (!area)
        return (RasterBounds){0};
    return (RasterBounds){
        (int)fminf(width, fmaxf(0, floorf(left))),
        (int)fminf(RASTER_HEIGHT, fmaxf(0, floorf(p->ymin))),
        (int)fminf(width, fmaxf(0, ceilf(right))),
        (int)fminf(RASTER_HEIGHT, fmaxf(0, ceilf(p->ymax))),
    };
}

static void capture_texture_banks(RasterScene *scene)
{
    memset(scene->texture, 0, sizeof scene->texture);
    memset(scene->palette, 0, sizeof scene->palette);
    for (int bank = 0; bank < VRAM_BANKS; bank++) {
        VramPlace place = vram_place(bank);
        if (place.use == VRAM_TEXTURE && place.slot < 4)
            memcpy(scene->texture + place.slot * 0x20000, vram_bank(bank), vram_bank_size(bank));
    }
    /* Overlapping palette maps resolve to the first mapped bank. */
    for (int bank = VRAM_BANKS - 1; bank >= 0; bank--) {
        VramPlace place = vram_place(bank);
        if (place.use == VRAM_TEXPAL && place.slot < 6)
            memcpy(scene->palette + place.slot * 0x4000, vram_bank(bank), vram_bank_size(bank));
    }
}

static double texture_density_squared(const Vert *a, const Vert *b, float span)
{
    double ds = ((double)b->s - a->s) / span, dt = ((double)b->t - a->t) / span;
    return ds * ds + dt * dt;
}

static void capture_texture_rectangle(Poly *p, int fractional)
{
    p->texture_corners = 0;
    p->texture_density_squared = INFINITY;
    if (p->n != 4 || !p->linear_w || !(p->tex_param >> 26 & 7))
        return;

    float left = p->v[0].x, right = left;
    for (int i = 1; i < 4; i++) {
        left = fminf(left, p->v[i].x);
        right = fmaxf(right, p->v[i].x);
    }
    if (!fractional && (left != (int)left || right != (int)right ||
                         p->ymin != (int)p->ymin || p->ymax != (int)p->ymax))
        return;
    const Vert *corners[4];
    if (!texture_rectangle(p, left, right, corners))
        return;

    p->texture_corners = 1u << 8;
    for (unsigned int i = 0; i < 4; i++)
        p->texture_corners |= (unsigned int)(corners[i] - p->v) << (2 * i);
    float width = right - left, height = p->ymax - p->ymin;
    double x = fmax(texture_density_squared(corners[0], corners[1], width),
                    texture_density_squared(corners[2], corners[3], width));
    double y = fmax(texture_density_squared(corners[0], corners[2], height),
                    texture_density_squared(corners[1], corners[3], height));
    /* The maximum derivative on each axis is at one of its parallel edges.
     * Leave headroom for the shader's single-precision interpolation. */
    p->texture_density_squared = (float)(fmax(x, y) * 1.0001);
}

static void index_raster(RasterInput *input, int count, int wide, int fractional)
{
    RasterScene *scene = &input->scene;
    RasterTiles *tiles = &input->tiles;
    input->polygon_count = count;
    int width = wide ? RASTER_WIDE_SPAN : RASTER_WIDTH;
    int columns = wide ? RASTER_WIDE_TILE_COLS : RASTER_TILE_COLS;
    input->tiles_used = columns * RASTER_TILE_ROWS;
    input->outside = 0;
    input->outside_textured = 0;
    static RasterBounds bounds[MAX_POLY];
    unsigned int cursor[RASTER_TILES] = {0};
    unsigned short run[RASTER_HEIGHT] = {0};
    unsigned char in_mask[RASTER_HEIGHT] = {0};
    for (int i = 0; i < count; i++) {
        RasterPrimitive *primitive = &scene->primitives[i];
        Poly *p = &primitive->polygon;
        capture_texture_rectangle(p, fractional);
        RasterBounds b = raster_bounds(p, width);
        if (wide && b.left < b.right && b.top < b.bottom &&
            (b.right <= RASTER_WIDE_MARGIN || b.left >= RASTER_WIDE_MARGIN + RASTER_WIDTH)) {
            input->outside++;
            unsigned int format = p->tex_param >> 26 & 7;
            input->outside_textured += format == 1 || format == 6;
        }
        int mask = ((p->attr >> 4) & 3) == 3 && !((p->attr >> 24) & 63);
        for (int y = b.top; y < b.bottom; y++) {
            if (mask && !in_mask[y])
                run[y]++;
            in_mask[y] = (unsigned char)mask;
            primitive->shadow_run[y] = run[y];
        }
        bounds[i] = (RasterBounds){
            b.left / RASTER_TILE_SIZE, b.top / RASTER_TILE_SIZE,
            (b.right + RASTER_TILE_SIZE - 1) / RASTER_TILE_SIZE,
            (b.bottom + RASTER_TILE_SIZE - 1) / RASTER_TILE_SIZE,
        };
        for (int y = bounds[i].top; y < bounds[i].bottom; y++)
            for (int x = bounds[i].left; x < bounds[i].right; x++)
                cursor[y * columns + x]++;
    }
    tiles->offsets[0] = 0;
    for (unsigned int i = 0; i < input->tiles_used; i++) {
        tiles->offsets[i + 1] = tiles->offsets[i] + cursor[i];
        cursor[i] = tiles->offsets[i];
    }
    /* A tile's input order is the same as the CPU rasterizer's draw order. */
    for (int i = 0; i < count; i++)
        for (int y = bounds[i].top; y < bounds[i].bottom; y++)
            for (int x = bounds[i].left; x < bounds[i].right; x++)
                tiles->indices[cursor[y * columns + x]++] = (unsigned short)i;
}

static void capture_raster(RasterInput *input, const Poly *const *order, int count,
                           const RenderRegisters *registers, int wide)
{
    RasterScene *scene = &input->scene;
    scene->registers = *registers;
    scene->w_buffer = w_buffer_now;
    capture_texture_banks(scene);
    for (int i = 0; i < count; i++)
        scene->primitives[i].polygon = *order[i];
    index_raster(input, count, wide, 0);
}

const RasterInput *gpu3d_raster_input_scaled(unsigned int scale)
{
    const RasterInput *stock = gpu3d_raster_input();
    if (!stock || scale <= 1 || !stock_fractional[stock_list])
        return stock;
    if (scaled_input.serial == stock->serial)
        return &scaled_input;

    /* The captured VRAM may differ from live VRAM by the time the host presents. */
    RasterScene *scene = &scaled_input.scene;
    scene->registers = stock->scene.registers;
    scene->w_buffer = stock->scene.w_buffer;
    memcpy(scene->texture, stock->scene.texture, sizeof scene->texture);
    memcpy(scene->palette, stock->scene.palette, sizeof scene->palette);
    int count = stock->polygon_count;
    for (int i = 0; i < count; i++) {
        Poly *p = &scene->primitives[i].polygon;
        *p = stock->scene.primitives[i].polygon;
        const ProjectionPoint *projection = stock_projection[stock_list][stock_order[i] - lists[stock_list]];
        p->ymin = p->ymax = projection[0].y;
        for (int j = 0; j < p->n; j++) {
            p->v[j].x = projection[j].x;
            p->v[j].y = projection[j].y;
            p->ymin = fminf(p->ymin, projection[j].y);
            p->ymax = fmaxf(p->ymax, projection[j].y);
        }
    }
    index_raster(&scaled_input, count, 0, 1);
    scaled_input.serial = stock->serial;
    return &scaled_input;
}

static int polygon_order(const Poly *polygons, int count, int order_translucent, const Poly **order)
{
    int n = 0;
    for (int i = 0; i < count; i++)
        if (!polygons[i].translucent)
            order[n++] = &polygons[i];
    qsort(order, (size_t)n, sizeof *order, by_y);
    int opaque = n;
    for (int i = 0; i < count; i++)
        if (polygons[i].translucent)
            order[n++] = &polygons[i];
    if (order_translucent)
        qsort(order + opaque, (size_t)(n - opaque), sizeof *order, by_y);
    return n;
}

static void render(int list, const RenderRegisters *r)
{
    unsigned int cc = r->clear_color, dc = r->control;
    unsigned int color = expand_rgb555(cc);
    unsigned char alpha = (cc >> 16) & 31;
    unsigned char flags = (cc >> 24) & 63;
    if (cc & 0x8000)
        flags |= PIXEL_FOG;
    Pixel clear = {(float)r->clear_depth, color, flags, alpha, NO_TRANSLUCENT_ID, 31};
    w_buffer_now = w_buffer[list];
    memset(shadow_stencil, 0, sizeof shadow_stencil);
    memset(last_shadow_mask, 0, sizeof last_shadow_mask);
    for (int y = 0; y < 192; y++)
        for (int x = 0; x < 256; x++)
            upper_pixels[y][x] = clear;
    static const Poly *order[MAX_POLY];
    int n = 0;
    static int trace = -1;
    if (trace < 0) trace = getenv("FFTA2_TRACE_3D") != 0;
    if (trace) { /* FFTA2_TRACE_3D: each list's size and its large translucent polygons */
        int opaque = 0;
        for (int i = 0; i < nlist[list]; i++) opaque += !lists[list][i].translucent;
        fprintf(stderr, "3d: %d polygons (%d opaque), dispcnt %04x, clear %08x, w-buffer %d, manual sort %d\n", nlist[list], opaque, dc, cc, w_buffer[list], manual_sort[list]);
        float zo[2] = {1e9f, -1e9f}, zt[2] = {1e9f, -1e9f};
        for (int i = 0; i < nlist[list]; i++)
            for (int k = 0; k < lists[list][i].n; k++) {
                float *r = lists[list][i].translucent ? zt : zo, z = lists[list][i].v[k].z;
                if (z < r[0]) r[0] = z;
                if (z > r[1]) r[1] = z;
            }
        fprintf(stderr, "  z: opaque %.0f-%.0f translucent %.0f-%.0f\n", zo[0], zo[1], zt[0], zt[1]);
        double rgb[3] = {0, 0, 0}; int nv = 0, untex = 0;
        for (int i = 0; i < nlist[list]; i++) {
            if (lists[list][i].translucent) continue;
            untex += !((lists[list][i].tex_param >> 26) & 7);
            for (int k = 0; k < lists[list][i].n; k++) {
                rgb[0] += (int)lists[list][i].v[k].r >> 3;
                rgb[1] += (int)lists[list][i].v[k].g >> 3;
                rgb[2] += (int)lists[list][i].v[k].b >> 3;
                nv++;
            }
        }
        if (nv) fprintf(stderr, "  opaque vertex colour mean %.1f %.1f %.1f (of 63); %d untextured\n", rgb[0] / nv, rgb[1] / nv, rgb[2] / nv, untex);
        for (int i = 0; i < nlist[list]; i++) {
            const Poly *q = &lists[list][i];
            float area = 0;
            for (int k = 0; k < q->n; k++) area += q->v[k].x * q->v[(k + 1) % q->n].y - q->v[(k + 1) % q->n].x * q->v[k].y;
            if (fabsf(area) / 2 > 8000)
                fprintf(stderr, "  poly %d: area %.0f attr %08x tex %08x %s v0 (%.1f %.1f z %.0f w %.3f)\n", i, fabsf(area) / 2,
                        q->attr, q->tex_param, q->translucent ? "translucent" : "opaque", q->v[0].x, q->v[0].y, q->v[0].z, 1.0f / q->v[0].w);
        }
    }
    n = polygon_order(lists[list], nlist[list], !manual_sort[list], stock_order);
    if (raster_enabled) {
        if (++raster_serial == 0)
            ++raster_serial;
        raster_input.serial = raster_serial;
        capture_raster(&raster_input, stock_order, n, r, 0);
        stock_list = list;
    }
    for (int i = 0; i < n; i++)
        draw(stock_order[i], r);
    if (raster_enabled && nwide[list]) {
        n = polygon_order(wide_lists[list], nwide[list], !manual_sort[list], order);
        capture_raster(&wide_input, order, n, r, 1);
        wide_input.serial = raster_input.serial;
    } else {
        wide_input.serial = 0;
    }
    apply_edge_colors(r);
    resolve_pixels(r);
}

void gpu3d_vblank(void)
{
    if (!swap_pending && !have_rendered)
        return;
    RenderRegisters current;
    read_render_registers(&current);
    if (swap_pending) {
        swap_pending = 0;
        manual_sort[building] = swap_param & 1;
        w_buffer[building] = (swap_param >> 1) & 1;
        render(building, &current);
        building ^= 1;
        nlist[building] = nwide[building] = 0;
        stock_fractional[building] = 0;
        if (battle_wide_active())
            battle_wide_swap();
        have_rendered = 1;
    } else if (memcmp(&current, &last_render, sizeof current) != 0) {
        render(building ^ 1, &current);
    }
    memcpy(&last_render, &current, sizeof current);
}

void gpu3d_reset(void)
{
    mtx_identity(proj); mtx_identity(pos); mtx_identity(vec); mtx_identity(tex);
    proj_sp = pos_sp = tex_sp = stack_overflow = 0;
    clip_dirty = 1;
    nlist[0] = nlist[1] = nwide[0] = nwide[1] = 0;
    stock_fractional[0] = stock_fractional[1] = 0;
    building = 0;
    swap_pending = have_rendered = 0;
    raster_input.serial = 0;
    fifo_ncmds = fifo_nparams = 0;
    port_n = 0;
    memset(gpu3d_alpha, 0, sizeof gpu3d_alpha);
}
