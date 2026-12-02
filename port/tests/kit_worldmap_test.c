/* The world map's data files (kit_worldmap.h) against an independent decode.
 * kit_worldmap_test ROM OUTDIR ORACLE: ORACLE is the table kit_worldmap_test.sh
 * has Python write from tools/ffta2fs.py's bytes (L lookup map, G graph
 * file, N node, P route point, E edge, S spline sample: float bits of x and
 * y). Every line is compared; then checks of the layout's reading that the
 * oracle shares with the kit, bad arguments, truncated and edited copies,
 * a contact sheet PNG, and a second kit_open. */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>

#include "kit.h"
#include "kit_assets.h"
#include "kit_worldmap.h"
#include "romfs.h"

static int checks, failures;

#define CHECK(cond, ...) \
    do { \
        checks++; \
        if (!(cond)) { \
            failures++; \
            if (failures <= 30) { \
                printf("FAIL %s:%d: ", __FILE__, __LINE__); \
                printf(__VA_ARGS__); \
                printf("\n"); \
            } \
        } \
    } while (0)

static int all_zero(const void *p, size_t n)
{
    const unsigned char *b = p;
    for (size_t i = 0; i < n; i++)
        if (b[i])
            return 0;
    return 1;
}

/* An exact-size heap copy, so a read past N is an ASan error. */
static unsigned char *copy(const unsigned char *d, unsigned int n)
{
    unsigned char *c = malloc(n ? n : 1);
    if (c && n)
        memcpy(c, d, n);
    return c;
}

static unsigned int bits(float f)
{
    unsigned int u;
    memcpy(&u, &f, sizeof u);
    return u;
}

/* graph id -1, -2, 1..20 to 0..21 */
static int gslot(int g) { return g == KIT_WORLDMAP_GRAPH_WORLD ? 0 : g == KIT_WORLDMAP_GRAPH_SHIP ? 1 : g + 1; }
static int gid(int k) { return k == 0 ? KIT_WORLDMAP_GRAPH_WORLD : k == 1 ? KIT_WORLDMAP_GRAPH_SHIP : k - 1; }

enum { GRAPHS = 22 };

/* ------------------------------------------------------------ sheet */

static void dot(KitBitmap *b, int x, int y, int r, unsigned int c)
{
    for (int j = y - r; j <= y + r; j++)
        for (int i = x - r; i <= x + r; i++)
            if (i >= 0 && j >= 0 && i < b->img.w && j < b->img.h)
                b->px[(size_t)j * b->img.w + i] = c;
}

static unsigned int area_colour(int id)
{
    if (id == 0)
        return UI_RGBA(30, 30, 36, 255);
    unsigned int h = (unsigned int)id * 2654435761u;
    return UI_RGBA(60 + (h >> 8 & 127), 60 + (h >> 16 & 127), 60 + (h >> 24 & 127), 255);
}

/* SRC (premultiplied) over SHEET at X0, Y0. */
static void put(KitBitmap *sheet, const UiImage *src, int x0, int y0)
{
    for (int y = 0; y < src->h && y0 + y < sheet->img.h; y++)
        for (int x = 0; x < src->w && x0 + x < sheet->img.w; x++) {
            unsigned int s = src->px[(size_t)y * src->w + x], a = s >> 24;
            unsigned int *d = &sheet->px[(size_t)(y0 + y) * sheet->img.w + x0 + x];
            unsigned int out = 0;
            for (int k = 0; k < 32; k += 8) {
                unsigned int c = (s >> k & 255) + (*d >> k & 255) * (255 - a) / 255;
                out |= (c > 255 ? 255 : c) << k;
            }
            *d = out;
        }
}

/* Graph G's routes (sampled along the spline) and nodes at X0, Y0. */
static void draw_graph(KitBitmap *b, int g, int x0, int y0, unsigned int route, unsigned int node)
{
    KitWorldGraph gr;
    KitWorldEdge e;
    KitWorldPoint p;
    if (kit_worldmap_graph(g, &gr) != 0)
        return;
    for (int i = 0; i < gr.edges; i++) {
        if (kit_worldmap_graph_edge(g, i, &e) != 0)
            continue;
        int n = e.last - e.first + 1;
        for (int k = 0; k <= (n - 1) * 64; k++) {
            float x, y;
            if (kit_worldmap_graph_route(g, i, 0, (float)k / 64.0f, &x, &y) == 0)
                dot(b, x0 + (int)lrintf(x), y0 + (int)lrintf(y), 0, route);
        }
    }
    for (int i = 0; i < gr.nodes; i++)
        if (kit_worldmap_graph_node(g, i, &p) == 0)
            dot(b, x0 + p.x, y0 + p.y, 1, node);
}

static void write_sheet(const char *outdir)
{
    KitBitmap sheet;
    int W = 800, H = 256 + 16 + 5 * 120 + 300;
    if (kit_bitmap_new(&sheet, W, H) != 0)
        return;
    for (size_t i = 0; i < (size_t)W * H; i++)
        sheet.px[i] = UI_RGBA(16, 16, 20, 255);
    /* the world lookup at 1 map pixel per pixel, World.bin and the ship
     * line over it (both in world map pixels) */
    KitWorldLookup l;
    if (kit_worldmap_lookup(KIT_WORLDMAP_LOOKUP_WORLD, &l) == 0)
        for (int y = 0; y < 2 * l.height && y < 256; y++)
            for (int x = 0; x < 2 * l.width && x < 512; x++)
                sheet.px[(size_t)y * W + x] = area_colour(kit_worldmap_area_at(KIT_WORLDMAP_LOOKUP_WORLD, x, y));
    draw_graph(&sheet, KIT_WORLDMAP_GRAPH_WORLD, 0, 0, UI_RGBA(255, 255, 255, 255), UI_RGBA(255, 40, 40, 255));
    draw_graph(&sheet, KIT_WORLDMAP_GRAPH_SHIP, 0, 0, UI_RGBA(0, 230, 255, 255), UI_RGBA(0, 120, 255, 255));
    /* the mini lookup */
    if (kit_worldmap_lookup(KIT_WORLDMAP_LOOKUP_MINI, &l) == 0)
        for (int y = 0; y < 2 * l.height && y < 256; y++)
            for (int x = 0; x < 2 * l.width && x < 272; x++)
                sheet.px[(size_t)y * W + 528 + x] = area_colour(kit_worldmap_area_at(KIT_WORLDMAP_LOOKUP_MINI, x, y));
    /* the 20 area graphs, 1 pixel per unit, 4 to a row */
    for (int a = 1; a <= 20; a++) {
        int bx = ((a - 1) % 4) * 200, by = 272 + ((a - 1) / 4) * 120;
        for (int y = 0; y < 112; y++)
            for (int x = 0; x < 192; x++)
                sheet.px[(size_t)(by + y) * W + bx + x] = UI_RGBA(40, 44, 52, 255);
        draw_graph(&sheet, a, bx, by, UI_RGBA(250, 220, 120, 255), UI_RGBA(255, 60, 60, 255));
    }
    /* World_gra, the texture the world map's palettes go on
     * (WorldMap_Init.c:154, :215-217), for reference only: it is an atlas
     * of pieces, not in map pixels, so nothing is drawn over it */
    UiImage img;
    int tex = kit_texture_find("World_gra", KIT_LANG_US);
    if (tex >= 0 && kit_texture_image(tex, 0, &img) == 0) {
        printf("World_gra: %dx%d\n", img.w, img.h);
        put(&sheet, &img, 0, 272 + 5 * 120);
    }
    char path[1024];
    snprintf(path, sizeof path, "%s/worldmap_data.png", outdir);
    CHECK(kit_write_png(&sheet.img, path) == 0, "write %s", path);
    printf("sheet: %s\n", path);
    kit_bitmap_free(&sheet);
}

/* ------------------------------------------------- synthetic graphs */

static void put16(unsigned char *p, int v) { p[0] = (unsigned char)v, p[1] = (unsigned char)(v >> 8); }
static void put32(unsigned char *p, unsigned int v)
{
    p[0] = (unsigned char)v, p[1] = (unsigned char)(v >> 8), p[2] = (unsigned char)(v >> 16), p[3] = (unsigned char)(v >> 24);
}

/* 2 nodes, 1 edge 0-1 over points FIRST..LAST, POINTS route points. */
static unsigned int make_graph(unsigned char *d, int points, int first, int last)
{
    put32(d, 2), put32(d + 4, 1);
    put16(d + 8, 0), put16(d + 10, 0), put16(d + 12, 10), put16(d + 14, 0);
    put16(d + 16, 0), put16(d + 18, 1), put16(d + 20, first), put16(d + 22, last);
    for (int i = 0; i < points; i++)
        put16(d + 24 + 4 * i, i), put16(d + 26 + 4 * i, 2 * i);
    return 24 + 4u * (unsigned int)points;
}

/* ---------------------------------------------------------------- main */

int main(int argc, char **argv)
{
    if (argc < 4) {
        printf("usage: kit_worldmap_test ROM OUTDIR ORACLE\n");
        return 2;
    }
    KitWorldLookup l;
    KitWorldGraph g;
    KitWorldPoint p;
    KitWorldEdge e;
    float fx, fy;

    /* before a ROM is open every call fails, and does not stick */
    CHECK(kit_worldmap_lookup(KIT_WORLDMAP_LOOKUP_WORLD, &l) == -1 && all_zero(&l, sizeof l), "no ROM: lookup");
    CHECK(kit_worldmap_area_at(KIT_WORLDMAP_LOOKUP_WORLD, 10, 10) == -1, "no ROM: area at");
    CHECK(kit_worldmap_graph(KIT_WORLDMAP_GRAPH_WORLD, &g) == -1 && all_zero(&g, sizeof g), "no ROM: graph");
    CHECK(kit_worldmap_graph_node(1, 0, &p) == -1 && all_zero(&p, sizeof p), "no ROM: node");
    fx = fy = 1;
    CHECK(kit_worldmap_graph_route(KIT_WORLDMAP_GRAPH_SHIP, 0, 0, 0, &fx, &fy) == -1 && fx == 0 && fy == 0,
          "no ROM: route");

    if (kit_open(argv[1]) != 0) {
        printf("kit_worldmap_test: cannot open %s\n", argv[1]);
        return 1;
    }
    FILE *f = fopen(argv[3], "r");
    if (!f) {
        printf("kit_worldmap_test: no oracle %s\n", argv[3]);
        return 1;
    }

    int olookups = 0, ographs = 0, onodes = 0, opoints = 0, oedges = 0, osamples = 0;
    int nodes_of[GRAPHS] = {0}, edges_of[GRAPHS] = {0}, points_of[GRAPHS] = {0};
    unsigned int size_of[GRAPHS] = {0}, lookup_size[KIT_WORLDMAP_LOOKUPS] = {0};
    static char line[4096];
    while (fgets(line, sizeof line, f)) {
        int k, a[8];
        unsigned int u1, u2;
        char s1[256], s2[256], path[256];
        if (line[0] == 'L' &&
            sscanf(line, "L %d %d %d %d %d %d %u %255s %255s %u", &k, &a[0], &a[1], &a[2], &a[3], &a[4], &u1, s1, s2,
                   &u2) == 10) {
            olookups++;
            int ok = kit_worldmap_lookup(k, &l);
            CHECK(ok == 0, "lookup %d", k);
            CHECK(l.size == (unsigned int)a[0] && l.width == a[1] && l.height == a[2] && l.split_x == a[3] &&
                      l.cell_bytes == (unsigned int)a[4],
                  "lookup %d header: size %u %dx%d split %d cells %u (tool %d %dx%d %d %d)", k, l.size, l.width,
                  l.height, l.split_x, l.cell_bytes, a[0], a[1], a[2], a[3], a[4]);
            /* the file holds the cells and nothing after them */
            CHECK(l.size == 0x28 + l.cell_bytes, "lookup %d: %u bytes for %u cell bytes", k, l.size, l.cell_bytes);
            char want[256];
            int n = 0;
            for (int i = 0; i < 16; i++)
                n += snprintf(want + n, sizeof want - (size_t)n, i ? ",%d" : "%d", l.left[i]);
            CHECK(strcmp(want, s1) == 0, "lookup %d left ids %s (tool %s)", k, want, s1);
            n = 0;
            for (int i = 0; i < 16; i++)
                n += snprintf(want + n, sizeof want - (size_t)n, i ? ",%d" : "%d", l.right[i]);
            CHECK(strcmp(want, s2) == 0, "lookup %d right ids %s (tool %s)", k, want, s2);
            /* the area of every map pixel */
            unsigned char *grid = malloc((size_t)4 * l.width * l.height);
            if (grid) {
                int bad = 0;
                for (int y = 0; y < 2 * l.height; y++)
                    for (int x = 0; x < 2 * l.width; x++) {
                        int v = kit_worldmap_area_at(k, x, y);
                        bad += v < 0 || v > 255;
                        grid[(size_t)y * 2 * l.width + x] = (unsigned char)v;
                    }
                CHECK(bad == 0 && (unsigned int)crc32(0, grid, (unsigned int)(4 * l.width * l.height)) == u2,
                      "lookup %d: the area grid differs from the tool's", k);
                free(grid);
            }
            /* the raw bytes romfs reads are ffta2fs's */
            unsigned int rs = 0;
            unsigned char *raw = romfs_read(kit_worldmap_lookup_path(k), &rs);
            CHECK(raw && rs == (unsigned int)a[0] && (unsigned int)crc32(0, raw, rs) == u1, "lookup %d bytes", k);
            free(raw);
            if (k >= 0 && k < KIT_WORLDMAP_LOOKUPS)
                lookup_size[k] = (unsigned int)a[0];
        } else if (line[0] == 'G' &&
                   sscanf(line, "G %d %d %d %d %d %d %u %255s", &k, &a[0], &a[1], &a[2], &a[3], &a[4], &u1, path) == 8) {
            ographs++;
            int s = gslot(k);
            CHECK(kit_worldmap_graph(k, &g) == 0, "graph %d", k);
            CHECK(g.nodes == a[0] && g.edges == a[1] && g.points == a[2] && g.size == (unsigned int)a[3],
                  "graph %d counts %d %d %d size %u (tool %d %d %d %d)", k, g.nodes, g.edges, g.points, g.size, a[0],
                  a[1], a[2], a[3]);
            /* the edges use exactly the route points the file holds, and
             * the file ends with them */
            CHECK(a[4] == g.points, "graph %d: edges use %d of %d route points", k, a[4], g.points);
            CHECK(g.size == 8 + 4u * (unsigned int)g.nodes + 8u * (unsigned int)g.edges + 4u * (unsigned int)g.points,
                  "graph %d: bytes after the route points", k);
            const char *kp = kit_worldmap_graph_path(k);
            CHECK(kp && strcmp(kp, path) == 0, "graph %d path %s (tool %s)", k, kp ? kp : "(null)", path);
            unsigned int rs = 0;
            unsigned char *raw = kp ? romfs_read(kp, &rs) : NULL;
            CHECK(raw && rs == (unsigned int)a[3] && (unsigned int)crc32(0, raw, rs) == u1, "graph %d bytes", k);
            free(raw);
            if (s >= 0 && s < GRAPHS)
                nodes_of[s] = g.nodes, edges_of[s] = g.edges, points_of[s] = g.points, size_of[s] = g.size;
        } else if (line[0] == 'N' && sscanf(line, "N %d %d %d %d", &k, &a[0], &a[1], &a[2]) == 4) {
            onodes++;
            CHECK(kit_worldmap_graph_node(k, a[0], &p) == 0 && p.x == a[1] && p.y == a[2], "graph %d node %d", k, a[0]);
        } else if (line[0] == 'P' && sscanf(line, "P %d %d %d %d", &k, &a[0], &a[1], &a[2]) == 4) {
            opoints++;
            CHECK(kit_worldmap_graph_point(k, a[0], &p) == 0 && p.x == a[1] && p.y == a[2], "graph %d point %d", k,
                  a[0]);
        } else if (line[0] == 'E' && sscanf(line, "E %d %d %d %d %d %d", &k, &a[0], &a[1], &a[2], &a[3], &a[4]) == 6) {
            oedges++;
            CHECK(kit_worldmap_graph_edge(k, a[0], &e) == 0 && e.a == a[1] && e.b == a[2] && e.first == a[3] &&
                      e.last == a[4],
                  "graph %d edge %d", k, a[0]);
        } else if (line[0] == 'S' && sscanf(line, "S %d %d %d %d %x %x", &k, &a[0], &a[1], &a[2], &u1, &u2) == 6) {
            osamples++;
            float u = (float)a[2] / 240.0f;
            CHECK(kit_worldmap_graph_route(k, a[0], a[1], u, &fx, &fy) == 0 && bits(fx) == u1 && bits(fy) == u2,
                  "graph %d edge %d reverse %d k %d: %08x %08x (tool %08x %08x)", k, a[0], a[1], a[2], bits(fx),
                  bits(fy), u1, u2);
        }
    }
    fclose(f);

    /* the oracle enumerated what the kit enumerates */
    CHECK(olookups == KIT_WORLDMAP_LOOKUPS, "lookups: tool %d", olookups);
    CHECK(ographs == GRAPHS, "graphs: tool %d", ographs);
    int knodes = 0, kedges = 0, kpoints = 0;
    for (int s = 0; s < GRAPHS; s++)
        if (kit_worldmap_graph(gid(s), &g) == 0)
            knodes += g.nodes, kedges += g.edges, kpoints += g.points;
    CHECK(onodes > 0 && knodes == onodes, "nodes: kit %d, tool %d", knodes, onodes);
    CHECK(oedges > 0 && kedges == oedges, "edges: kit %d, tool %d", kedges, oedges);
    CHECK(opoints > 0 && kpoints == opoints, "route points: kit %d, tool %d", kpoints, opoints);
    CHECK(osamples > 0, "spline samples: tool %d", osamples);
    printf("lookups %d, graphs %d: nodes %d, edges %d, route points %d, spline samples %d\n", olookups, ographs, knodes,
           kedges, kpoints, osamples);

    /* the reading itself: World.bin node a - 1 (gWorldMapAreaPointIndices)
     * lies in area a of world_mini.bin */
    int inside = 0;
    for (int a = 1; a <= 20; a++) {
        int n = kit_worldmap_area_point(a);
        if (n >= 0 && kit_worldmap_graph_node(KIT_WORLDMAP_GRAPH_WORLD, n, &p) == 0 &&
            kit_worldmap_area_at(KIT_WORLDMAP_LOOKUP_WORLD, p.x, p.y) == a)
            inside++;
    }
    CHECK(inside == 20, "World.bin nodes inside their area: %d of 20", inside);
    printf("World.bin nodes inside their world_mini.bin area: %d of 20\n", inside);
    /* every edge runs from node a's position to node b's, and the spline
     * passes through each route point at whole U */
    int ends = 0, ends_all = 0, through = 0, through_all = 0, ship_ends = 0;
    for (int s = 0; s < GRAPHS; s++) {
        int gg = gid(s);
        for (int i = 0; i < edges_of[s]; i++) {
            KitWorldPoint na, nb, pf, pl;
            if (kit_worldmap_graph_edge(gg, i, &e) != 0)
                continue;
            int ok = kit_worldmap_graph_node(gg, e.a, &na) == 0 && kit_worldmap_graph_node(gg, e.b, &nb) == 0 &&
                     kit_worldmap_graph_point(gg, e.first, &pf) == 0 && kit_worldmap_graph_point(gg, e.last, &pl) == 0 &&
                     na.x == pf.x && na.y == pf.y && nb.x == pl.x && nb.y == pl.y;
            if (gg == KIT_WORLDMAP_GRAPH_SHIP)
                ship_ends += ok;
            ends += ok, ends_all++;
            for (int k = 0; k < e.last - e.first; k++)
                for (int r = 0; r < 2; r++) {
                    through_all++;
                    if (kit_worldmap_graph_point(gg, r ? e.last - k : e.first + k, &pf) == 0 &&
                        kit_worldmap_graph_route(gg, i, r, (float)k, &fx, &fy) == 0 && fx == (float)pf.x &&
                        fy == (float)pf.y)
                        through++;
                }
        }
    }
    CHECK(ends_all > 0 && ends == ends_all, "edges ending at their nodes: %d of %d", ends, ends_all);
    CHECK(through_all > 0 && through == through_all, "spline through the points: %d of %d", through, through_all);
    printf("edges ending at their nodes' positions: %d of %d (ship line %d)\n", ends, ends_all, ship_ends);
    /* the last point is reached at U = points - 1 */
    if (kit_worldmap_graph_edge(KIT_WORLDMAP_GRAPH_SHIP, 0, &e) == 0 &&
        kit_worldmap_graph_point(KIT_WORLDMAP_GRAPH_SHIP, e.last, &p) == 0 &&
        kit_worldmap_graph_route(KIT_WORLDMAP_GRAPH_SHIP, 0, 0, (float)(e.last - e.first), &fx, &fy) == 0)
        CHECK(fabsf(fx - (float)p.x) < 0.01f && fabsf(fy - (float)p.y) < 0.01f, "ship line end %f %f (%d %d)", fx, fy,
              p.x, p.y);

    /* bad arguments: every output zeroed */
    CHECK(kit_worldmap_lookup_path(-1) == NULL && kit_worldmap_lookup_path(KIT_WORLDMAP_LOOKUPS) == NULL, "lookup path");
    CHECK(kit_worldmap_lookup(-1, &l) == -1 && all_zero(&l, sizeof l), "lookup -1");
    CHECK(kit_worldmap_lookup(KIT_WORLDMAP_LOOKUPS, &l) == -1 && all_zero(&l, sizeof l), "lookup past the count");
    CHECK(kit_worldmap_lookup(0, NULL) == -1, "lookup NULL");
    CHECK(kit_worldmap_area_at(-1, 0, 0) == -1 && kit_worldmap_area_at(2, 0, 0) == -1, "area at, bad lookup");
    if (kit_worldmap_lookup(KIT_WORLDMAP_LOOKUP_WORLD, &l) == 0) {
        CHECK(kit_worldmap_area_at(0, -1, 10) == 0 && kit_worldmap_area_at(0, 10, -1) == 0 &&
                  kit_worldmap_area_at(0, 2 * l.width, 0) == 0 && kit_worldmap_area_at(0, 0, 2 * l.height) == 0 &&
                  kit_worldmap_area_at(0, 0x7fffffff, 0x7fffffff) == 0 && kit_worldmap_area_at(0, -0x7fffffff - 1, 0) == 0,
              "area at outside the map is 0");
    }
    CHECK(kit_worldmap_graph_path(0) == NULL && kit_worldmap_graph_path(21) == NULL &&
              kit_worldmap_graph_path(-3) == NULL,
          "graph path of area 0, 21, -3");
    CHECK(kit_worldmap_graph(0, &g) == -1 && all_zero(&g, sizeof g), "graph of area 0");
    CHECK(kit_worldmap_graph(21, &g) == -1 && kit_worldmap_graph(-3, &g) == -1, "graph 21, -3");
    CHECK(kit_worldmap_graph(1, NULL) == -1, "graph NULL");
    CHECK(kit_worldmap_area_point(0) == -1 && kit_worldmap_area_point(-1) == -1 && kit_worldmap_area_point(21) == -1 &&
              kit_worldmap_area_point(1) == 0 && kit_worldmap_area_point(20) == 19,
          "area node");
    for (int s = 0; s < GRAPHS; s++) {
        int gg = gid(s);
        CHECK(kit_worldmap_graph_node(gg, -1, &p) == -1 && all_zero(&p, sizeof p), "graph %d node -1", gg);
        CHECK(kit_worldmap_graph_node(gg, nodes_of[s], &p) == -1 && all_zero(&p, sizeof p), "graph %d node past", gg);
        CHECK(kit_worldmap_graph_point(gg, -1, &p) == -1 && kit_worldmap_graph_point(gg, points_of[s], &p) == -1 &&
                  all_zero(&p, sizeof p),
              "graph %d point -1 / past", gg);
        CHECK(kit_worldmap_graph_edge(gg, -1, &e) == -1 && kit_worldmap_graph_edge(gg, edges_of[s], &e) == -1 &&
                  all_zero(&e, sizeof e),
              "graph %d edge -1 / past", gg);
        fx = fy = 1;
        CHECK(kit_worldmap_graph_route(gg, edges_of[s], 0, 0, &fx, &fy) == -1 && fx == 0 && fy == 0,
              "graph %d route past", gg);
        CHECK(kit_worldmap_graph_route(gg, 0, 2, 0, &fx, &fy) == -1 && kit_worldmap_graph_route(gg, 0, -1, 0, &fx, &fy) == -1,
              "graph %d route reverse 2, -1", gg);
        CHECK(kit_worldmap_graph_route(gg, 0, 0, NAN, &fx, &fy) == -1 &&
                  kit_worldmap_graph_route(gg, 0, 0, INFINITY, &fx, &fy) == -1 &&
                  kit_worldmap_graph_route(gg, 0, 0, 1e9f, &fx, &fy) == -1,
              "graph %d route at a bad U", gg);
        CHECK(kit_worldmap_graph_route(gg, 0, 0, 0, NULL, &fy) == -1 && kit_worldmap_graph_route(gg, 0, 0, 0, &fx, NULL) == -1,
              "graph %d route NULL", gg);
        CHECK(kit_worldmap_graph_node(gg, 0, NULL) == -1 && kit_worldmap_graph_edge(gg, 0, NULL) == -1 &&
                  kit_worldmap_graph_point(gg, 0, NULL) == -1,
              "graph %d NULL out", gg);
    }

    /* truncated copies: the files end with what the edges use, so every
     * shorter copy fails, and nothing is read past it */
    int cut_bad = 0, cut_total = 0;
    for (int s = 0; s < GRAPHS; s++) {
        unsigned int rs = 0;
        unsigned char *raw = romfs_read(kit_worldmap_graph_path(gid(s)), &rs);
        CHECK(raw && rs == size_of[s] && kit_worldmap_graph_in(raw, rs, &g) == 0 && g.nodes == nodes_of[s],
              "graph %d read", gid(s));
        for (unsigned int n = 0; raw && n < rs; n++) {
            unsigned char *c = copy(raw, n);
            KitWorldGraph cg;
            KitWorldPoint cp;
            KitWorldEdge ce;
            float cx = 1, cy = 1;
            cut_total++;
            if (kit_worldmap_graph_in(c, n, &cg) != -1 || !all_zero(&cg, sizeof cg) ||
                kit_worldmap_graph_node_in(c, n, 0, &cp) != -1 || kit_worldmap_graph_point_in(c, n, 0, &cp) != -1 ||
                !all_zero(&cp, sizeof cp) || kit_worldmap_graph_edge_in(c, n, 0, &ce) != -1 ||
                !all_zero(&ce, sizeof ce) || kit_worldmap_graph_route_in(c, n, 0, 0, 0.5f, &cx, &cy) != -1 || cx != 0 ||
                cy != 0)
                cut_bad++;
            free(c);
        }
        free(raw);
    }
    CHECK(cut_total > 0 && cut_bad == 0, "graphs: %d of %d truncated copies read", cut_bad, cut_total);
    for (int k = 0; k < KIT_WORLDMAP_LOOKUPS; k++) {
        unsigned int rs = 0;
        unsigned char *raw = romfs_read(kit_worldmap_lookup_path(k), &rs);
        CHECK(raw && rs == lookup_size[k] && kit_worldmap_lookup_in(raw, rs, &l) == 0, "lookup %d read", k);
        int bad = 0;
        for (unsigned int n = 0; raw && n < rs; n++) {
            unsigned char *c = copy(raw, n);
            KitWorldLookup cl;
            if (kit_worldmap_lookup_in(c, n, &cl) != -1 || !all_zero(&cl, sizeof cl) ||
                kit_worldmap_area_at_in(c, n, 2 * l.width - 1, 2 * l.height - 1) != -1 ||
                kit_worldmap_area_at_in(c, n, 0, 0) != -1)
                bad++;
            free(c);
        }
        CHECK(bad == 0, "lookup %d: %d truncated copies read", k, bad);
        /* edited headers */
        if (raw && rs >= 0x28) {
            unsigned char *c = copy(raw, rs);
            put16(c, 0);
            CHECK(kit_worldmap_lookup_in(c, rs, &l) == -1 && kit_worldmap_area_at_in(c, rs, 0, 0) == -1, "lookup %d width 0", k);
            memcpy(c, raw, rs);
            put16(c + 2, -5);
            CHECK(kit_worldmap_lookup_in(c, rs, &l) == -1, "lookup %d negative height", k);
            memcpy(c, raw, rs);
            put16(c, 0x7fff), put16(c + 2, 0x7fff);
            CHECK(kit_worldmap_lookup_in(c, rs, &l) == -1, "lookup %d cells past the file", k);
            memcpy(c, raw, rs);
            put16(c + 4, 0);   /* split 0: every cell takes the right ids */
            CHECK(kit_worldmap_lookup_in(c, rs, &l) == 0 && kit_worldmap_area_at_in(c, rs, 0, 0) == c[0x18 + (c[0x28] & 15)],
                  "lookup %d split 0", k);
            free(c);
        }
        free(raw);
    }
    CHECK(kit_worldmap_lookup_in(NULL, 100, &l) == -1 && kit_worldmap_area_at_in(NULL, 100, 0, 0) == -1, "lookup NULL bytes");

    /* edited graphs (synthetic bytes) */
    unsigned char syn[24 + 4 * 40];
    unsigned int n = make_graph(syn, 3, 0, 2);
    CHECK(kit_worldmap_graph_in(syn, n, &g) == 0 && g.nodes == 2 && g.edges == 1 && g.points == 3, "synthetic graph");
    CHECK(kit_worldmap_graph_route_in(syn, n, 0, 0, 1.0f, &fx, &fy) == 0 && fx == 1.0f && fy == 2.0f,
          "synthetic route at 1");
    CHECK(kit_worldmap_graph_route_in(syn, n, 0, 1, 0.0f, &fx, &fy) == 0 && fx == 2.0f && fy == 4.0f,
          "synthetic route reversed at 0");
    CHECK(kit_worldmap_graph_in(syn, n + 3, &g) == 0 && g.points == 3, "trailing bytes short of a point are ignored");
    n = make_graph(syn, 3, 2, 1);
    CHECK(kit_worldmap_graph_in(syn, n, &g) == -1, "first after last");
    n = make_graph(syn, 3, 0, 3);
    CHECK(kit_worldmap_graph_in(syn, n, &g) == -1, "last past the points");
    n = make_graph(syn, 3, -1, 2);
    CHECK(kit_worldmap_graph_in(syn, n, &g) == -1, "first negative");
    n = make_graph(syn, 3, 1, 1);
    CHECK(kit_worldmap_graph_in(syn, n, &g) == 0 && kit_worldmap_graph_route_in(syn, n, 0, 0, 0, &fx, &fy) == -1,
          "a one-point edge parses and has no route");
    n = make_graph(syn, 40, 0, 31);
    CHECK(kit_worldmap_graph_in(syn, n, &g) == 0 && kit_worldmap_graph_route_in(syn, n, 0, 0, 30.5f, &fx, &fy) == 0,
          "a 32-point edge");
    n = make_graph(syn, 40, 0, 32);
    CHECK(kit_worldmap_graph_in(syn, n, &g) == -1, "a 33-point edge");
    n = make_graph(syn, 3, 0, 2);
    put16(syn + 18, 2);
    CHECK(kit_worldmap_graph_in(syn, n, &g) == -1, "edge node past the nodes");
    n = make_graph(syn, 3, 0, 2);
    put16(syn + 16, -1);
    CHECK(kit_worldmap_graph_in(syn, n, &g) == -1, "edge node negative");
    n = make_graph(syn, 3, 0, 2);
    put32(syn, 0xffffffffu);
    CHECK(kit_worldmap_graph_in(syn, n, &g) == -1, "node count -1");
    put32(syn, 0x7fffffffu);
    CHECK(kit_worldmap_graph_in(syn, n, &g) == -1 && kit_worldmap_graph_node_in(syn, n, 0, &p) == -1, "node count 2^31-1");
    put32(syn, 2), put32(syn + 4, 0x7fffffffu);
    CHECK(kit_worldmap_graph_in(syn, n, &g) == -1, "edge count 2^31-1");
    put32(syn, 0), put32(syn + 4, 0);
    CHECK(kit_worldmap_graph_in(syn, n, &g) == 0 && g.nodes == 0 && g.edges == 0 && g.points == (int)(n - 8) / 4,
          "an empty graph is only route points");
    CHECK(kit_worldmap_graph_in(NULL, 64, &g) == -1 && kit_worldmap_graph_in(syn, 7, &g) == -1, "NULL, short");

    write_sheet(argv[2]);

    /* another open reads the files again */
    KitWorldGraph before;
    KitWorldLookup lbefore;
    int ok1 = kit_worldmap_graph(KIT_WORLDMAP_GRAPH_WORLD, &before) == 0 &&
              kit_worldmap_lookup(KIT_WORLDMAP_LOOKUP_MINI, &lbefore) == 0;
    int a5 = kit_worldmap_area_at(KIT_WORLDMAP_LOOKUP_WORLD, 200, 100);
    if (kit_open(argv[1]) == 0) {
        CHECK(ok1 && kit_worldmap_graph(KIT_WORLDMAP_GRAPH_WORLD, &g) == 0 && memcmp(&g, &before, sizeof g) == 0 &&
                  kit_worldmap_lookup(KIT_WORLDMAP_LOOKUP_MINI, &l) == 0 && memcmp(&l, &lbefore, sizeof l) == 0 &&
                  kit_worldmap_area_at(KIT_WORLDMAP_LOOKUP_WORLD, 200, 100) == a5,
              "after a second open");
    } else {
        CHECK(0, "second open");
    }

    printf("kit_worldmap_test: %d checks, %d failures\n", checks, failures);
    return failures != 0;
}
