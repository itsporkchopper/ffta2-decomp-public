/* The world map's data files (kit_worldmap.h). Sources are src/ov003
 * unless another is named. */
#include "kit_worldmap.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "kit.h"
#include "romfs.h"

/* The spline below is the game's float arithmetic step for step; a fused
 * multiply-add would round differently. */
#pragma STDC FP_CONTRACT OFF

static unsigned int rd16(const unsigned char *p) { return p[0] | p[1] << 8; }
static int s16(const unsigned char *p) { return (short)rd16(p); }
static int s32(const unsigned char *p)
{
    unsigned int v = p[0] | p[1] << 8 | p[2] << 16 | (unsigned int)p[3] << 24;
    return v > 0x7fffffffu ? -(int)(~v) - 1 : (int)v;
}

/* ------------------------------------------------------------ names */

/* gWorldMapAreaFileNames[area] (WorldMap_LoadAreaMap.c:385-407): the
 * strings of gWorldMapArea15FileSuffix at the linker-alias offsets of
 * WorldMapAreaFileSuffixes.c:1-42 (area 0 "NONE" at 0x8, 1 "TARGO" at
 * 0x20, ..., 9 "MORLABELLA" at 0xac). */
static const char *const area_names[KIT_WORLDMAP_AREA_FILES] = {
    "NONE",  "TARGO",  "KAMOA",  "BATISTO", "BISGA",    "GRASS", "ALDANA", "SEDRY",  "GARELIA", "MORLABELLA", "FROGIS",
    "TRAMEDINO", "NAZAN", "AISEN", "SANDALSA", "LUPI", "DELGANTUA", "GOGUE", "CUSILI", "NEZLO", "ZELEIA",
};

const char *kit_worldmap_lookup_path(int which)
{
    if (which == KIT_WORLDMAP_LOOKUP_WORLD)
        return "worldmap/world_mini.bin";        /* gWorldMapWorldMiniPath, WorldMapResourceNames.c:54 */
    if (which == KIT_WORLDMAP_LOOKUP_MINI)
        return "worldmap/mini_world_mini.bin";   /* ov006 WorldMapMiniRuntime.c:65 */
    return NULL;
}

const char *kit_worldmap_graph_path(int graph)
{
    static char paths[KIT_WORLDMAP_AREA_FILES][48];
    if (graph == KIT_WORLDMAP_GRAPH_WORLD)
        return "worldmap/World.bin";       /* gWorldMapWorldPath, WorldMapResourceNames.c:55 */
    if (graph == KIT_WORLDMAP_GRAPH_SHIP)
        return "worldmap/ship_line.bin";   /* gWorldMapShipLinePath, :56 */
    if (graph < 1 || graph >= KIT_WORLDMAP_AREA_FILES)
        return NULL;
    if (!paths[graph][0])   /* gWorldMapAreaPathFmt, :62; WorldMap_LoadAreaMap.c:127 */
        snprintf(paths[graph], sizeof paths[graph], "worldmap/AREA_%02d_%s.bin", graph, area_names[graph]);
    return paths[graph];
}

int kit_worldmap_area_point(int area)
{
    /* gWorldMapAreaPointIndices[0..20] (WorldMapAreaIndexTables.c:3-7) */
    static const signed char point[KIT_WORLDMAP_AREA_FILES] = {
        -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19,
    };
    return area >= 0 && area < KIT_WORLDMAP_AREA_FILES ? point[area] : -1;
}

/* ------------------------------------------------------ the files */

/* Sources: the two lookups, World.bin, ship_line.bin, AREA 1-20. */
enum { SRC_GRAPH = KIT_WORLDMAP_LOOKUPS, SRC_COUNT = SRC_GRAPH + 2 + KIT_WORLDMAP_AREA_FILES };

static struct {
    unsigned int opened;
    unsigned char *d[SRC_COUNT];
    unsigned int size[SRC_COUNT];
    unsigned char tried[SRC_COUNT];
} files;

/* Source S of the open ROM, read once per kit_open (the kit hands out no
 * pointers into it, so the old bytes are freed). Nothing is tried before a
 * ROM is open, so an early call does not hide the file later. */
static const unsigned char *source(int s, unsigned int *size)
{
    *size = 0;
    if (!kit_ready())
        return NULL;
    if (files.opened != kit_open_count()) {
        for (int i = 0; i < SRC_COUNT; i++)
            free(files.d[i]);
        memset(&files, 0, sizeof files);
        files.opened = kit_open_count();
    }
    if (!files.tried[s]) {
        const char *path = s < SRC_GRAPH ? kit_worldmap_lookup_path(s)
                           : s == SRC_GRAPH ? kit_worldmap_graph_path(KIT_WORLDMAP_GRAPH_WORLD)
                           : s == SRC_GRAPH + 1 ? kit_worldmap_graph_path(KIT_WORLDMAP_GRAPH_SHIP)
                                                : kit_worldmap_graph_path(s - SRC_GRAPH - 2);
        files.tried[s] = 1;
        files.d[s] = path ? romfs_read(path, &files.size[s]) : NULL;
        if (!files.d[s])
            files.size[s] = 0;
    }
    *size = files.size[s];
    return files.d[s];
}

static const unsigned char *lookup_file(int which, unsigned int *size)
{
    *size = 0;
    return which >= 0 && which < KIT_WORLDMAP_LOOKUPS ? source(which, size) : NULL;
}

static const unsigned char *graph_file(int graph, unsigned int *size)
{
    *size = 0;
    if (graph == KIT_WORLDMAP_GRAPH_WORLD)
        return source(SRC_GRAPH, size);
    if (graph == KIT_WORLDMAP_GRAPH_SHIP)
        return source(SRC_GRAPH + 1, size);
    if (graph >= 1 && graph < KIT_WORLDMAP_AREA_FILES)
        return source(SRC_GRAPH + 2 + graph, size);
    return NULL;
}

/* ------------------------------------------------- area lookup maps */

enum { LOOKUP_LEFT = 8, LOOKUP_RIGHT = 0x18, LOOKUP_CELLS = 0x28 };

int kit_worldmap_lookup_in(const unsigned char *d, unsigned int size, KitWorldLookup *out)
{
    if (!out)
        return -1;
    memset(out, 0, sizeof *out);
    if (!d || size < LOOKUP_CELLS)
        return -1;
    int w = s16(d), h = s16(d + 2);
    if (w <= 0 || h <= 0)
        return -1;
    /* the largest index GetAreaAt can form: cell (w - 1, h - 1)
     * (WorldMap_GetAreaAt.c:10-15) */
    long long last = (long long)(h - 1) * w / 2 + (w - 1) / 2;
    if (LOOKUP_CELLS + last + 1 > (long long)size)
        return -1;
    out->width = w, out->height = h, out->split_x = s16(d + 4);
    for (int i = 0; i < 16; i++)
        out->left[i] = d[LOOKUP_LEFT + i], out->right[i] = d[LOOKUP_RIGHT + i];
    out->cell_bytes = (unsigned int)(last + 1);
    out->size = size;
    return 0;
}

int kit_worldmap_area_at_in(const unsigned char *d, unsigned int size, int x, int y)
{
    KitWorldLookup l;
    if (kit_worldmap_lookup_in(d, size, &l) != 0)
        return -1;
    /* WorldMap_GetAreaAt.c:8-17 (WorldMapMiniRuntime.c:1496-1505 the same) */
    if (x < 0 || y < 0 || x >= l.width * 2 || y >= l.height * 2)
        return 0;
    x /= 2, y /= 2;
    const int *ids = l.split_x > x ? l.left : l.right;
    int v = d[LOOKUP_CELLS + y * l.width / 2 + x / 2];
    if (x & 1)
        v >>= 4;
    return ids[v & 15];
}

int kit_worldmap_lookup(int which, KitWorldLookup *out)
{
    unsigned int size;
    const unsigned char *d = lookup_file(which, &size);
    if (!d) {
        if (out)
            memset(out, 0, sizeof *out);
        return -1;
    }
    return kit_worldmap_lookup_in(d, size, out);
}

int kit_worldmap_area_at(int which, int x, int y)
{
    unsigned int size;
    const unsigned char *d = lookup_file(which, &size);
    return d ? kit_worldmap_area_at_in(d, size, x, y) : -1;
}

/* ------------------------------------------------------ route graphs */

/* The graph's counts and table offsets, every edge checked
 * (kit_worldmap.h). */
typedef struct {
    int nodes, edges, points;
    unsigned int edge_at, point_at;
} Graph;

static int graph_parse(const unsigned char *d, unsigned int size, Graph *g)
{
    memset(g, 0, sizeof *g);
    if (!d || size < 8)
        return -1;
    int n = s32(d), e = s32(d + 4);
    if (n < 0 || e < 0)
        return -1;
    long long edge_at = 8 + 4LL * n, point_at = edge_at + 8LL * e;
    if (point_at > (long long)size)
        return -1;
    long long points = ((long long)size - point_at) / 4;
    for (int i = 0; i < e; i++) {
        const unsigned char *p = d + edge_at + 8LL * i;
        int a = s16(p), b = s16(p + 2), first = s16(p + 4), last = s16(p + 6);
        if (a < 0 || a >= n || b < 0 || b >= n || first < 0 || first > last || last >= points ||
            last - first + 1 > KIT_WORLDMAP_ROUTE_MAX)
            return -1;
    }
    *g = (Graph){n, e, (int)points, (unsigned int)edge_at, (unsigned int)point_at};
    return 0;
}

int kit_worldmap_graph_in(const unsigned char *d, unsigned int size, KitWorldGraph *out)
{
    Graph g;
    if (!out)
        return -1;
    memset(out, 0, sizeof *out);
    if (graph_parse(d, size, &g) != 0)
        return -1;
    *out = (KitWorldGraph){g.nodes, g.edges, g.points, size};
    return 0;
}

static int point_at(const unsigned char *p, KitWorldPoint *out)
{
    *out = (KitWorldPoint){s16(p), s16(p + 2)};
    return 0;
}

int kit_worldmap_graph_node_in(const unsigned char *d, unsigned int size, int i, KitWorldPoint *out)
{
    Graph g;
    if (!out)
        return -1;
    memset(out, 0, sizeof *out);
    if (graph_parse(d, size, &g) != 0 || i < 0 || i >= g.nodes)
        return -1;
    return point_at(d + 8 + 4LL * i, out);
}

int kit_worldmap_graph_point_in(const unsigned char *d, unsigned int size, int i, KitWorldPoint *out)
{
    Graph g;
    if (!out)
        return -1;
    memset(out, 0, sizeof *out);
    if (graph_parse(d, size, &g) != 0 || i < 0 || i >= g.points)
        return -1;
    return point_at(d + g.point_at + 4LL * i, out);
}

int kit_worldmap_graph_edge_in(const unsigned char *d, unsigned int size, int i, KitWorldEdge *out)
{
    Graph g;
    if (!out)
        return -1;
    memset(out, 0, sizeof *out);
    if (graph_parse(d, size, &g) != 0 || i < 0 || i >= g.edges)
        return -1;
    const unsigned char *p = d + g.edge_at + 8LL * i;
    *out = (KitWorldEdge){s16(p), s16(p + 2), s16(p + 4), s16(p + 6)};
    return 0;
}

/* WorldMap_ComputeCubicSpline.c:9-61: constant, linear, quadratic and
 * cubic coefficients of each piece of the natural cubic spline through
 * the N values V. Statement for statement, in float. */
typedef struct {
    float c0, c1, c2, c3;
} Piece;

static void compute_spline(const short *v, int n, float *work, Piece *c)
{
    int i, last = n - 1;
    float div;
    for (i = 0; i <= last; i++)
        c[i].c0 = v[i];
    c[0].c2 = c[last].c2 = 0;
    for (i = 1; i < last; i++)
        c[i].c2 = 3.0f * (c[i + 1].c0 + (c[i - 1].c0 - 2.0f * c[i].c0));
    work[0] = 0;
    for (i = 1; i < last; i++) {
        int prev = i - 1;
        div = 4.0f - work[prev];
        c[i].c2 = (c[i].c2 - c[prev].c2) / div;
        work[i] = 1.0f / div;
    }
    for (i = last - 1; i > 0; i--)
        c[i].c2 = c[i].c2 - c[i + 1].c2 * work[i];
    c[last].c1 = c[last].c3 = 0;
    for (i = 0; i < last; i++) {
        int next = i + 1;
        c[i].c3 = (c[next].c2 - c[i].c2) / 3.0f;
        c[i].c1 = ((c[next].c0 - c[i].c0) - c[i].c2) - c[i].c3;
    }
}

/* WorldMap_EvalCubicSpline.c:7-19 (N >= 2). */
static float eval_spline(float u, int n, const Piece *c)
{
    int m = n - 1;
    int idx = (int)floor((double)u);
    if (idx < 0)
        idx = 0;
    else if (idx >= m)
        idx = m - 1;
    float t = u - (float)idx;
    return c[idx].c0 + t * (c[idx].c1 + t * (c[idx].c2 + t * c[idx].c3));
}

int kit_worldmap_graph_route_in(const unsigned char *d, unsigned int size, int edge, int reverse, float u, float *x,
                                float *y)
{
    if (x)
        *x = 0;
    if (y)
        *y = 0;
    KitWorldEdge e;
    Graph g;
    if (!x || !y || (reverse != 0 && reverse != 1) || !isfinite(u) || u < -65536.0f || u > 65536.0f ||
        kit_worldmap_graph_edge_in(d, size, edge, &e) != 0 || graph_parse(d, size, &g) != 0)
        return -1;
    int n = e.last - e.first + 1;
    if (n < 2)
        return -1;
    /* the points in travel order (WorldMap_TravelWorldRoute.c:63-87,
     * WorldMap_TravelAreaRoute.c:51-71) */
    short px[KIT_WORLDMAP_ROUTE_MAX], py[KIT_WORLDMAP_ROUTE_MAX];
    for (int k = 0; k < n; k++) {
        const unsigned char *p = d + g.point_at + 4LL * (reverse ? e.last - k : e.first + k);
        px[k] = (short)s16(p), py[k] = (short)s16(p + 2);
    }
    float work[KIT_WORLDMAP_ROUTE_MAX];
    Piece cx[KIT_WORLDMAP_ROUTE_MAX], cy[KIT_WORLDMAP_ROUTE_MAX];
    compute_spline(px, n, work, cx);
    compute_spline(py, n, work, cy);
    *x = eval_spline(u, n, cx);
    *y = eval_spline(u, n, cy);
    return 0;
}

int kit_worldmap_graph(int graph, KitWorldGraph *out)
{
    unsigned int size;
    const unsigned char *d = graph_file(graph, &size);
    if (!d) {
        if (out)
            memset(out, 0, sizeof *out);
        return -1;
    }
    return kit_worldmap_graph_in(d, size, out);
}

int kit_worldmap_graph_node(int graph, int i, KitWorldPoint *out)
{
    unsigned int size;
    const unsigned char *d = graph_file(graph, &size);
    if (!d) {
        if (out)
            memset(out, 0, sizeof *out);
        return -1;
    }
    return kit_worldmap_graph_node_in(d, size, i, out);
}

int kit_worldmap_graph_edge(int graph, int i, KitWorldEdge *out)
{
    unsigned int size;
    const unsigned char *d = graph_file(graph, &size);
    if (!d) {
        if (out)
            memset(out, 0, sizeof *out);
        return -1;
    }
    return kit_worldmap_graph_edge_in(d, size, i, out);
}

int kit_worldmap_graph_point(int graph, int i, KitWorldPoint *out)
{
    unsigned int size;
    const unsigned char *d = graph_file(graph, &size);
    if (!d) {
        if (out)
            memset(out, 0, sizeof *out);
        return -1;
    }
    return kit_worldmap_graph_point_in(d, size, i, out);
}

int kit_worldmap_graph_route(int graph, int edge, int reverse, float u, float *x, float *y)
{
    unsigned int size;
    const unsigned char *d = graph_file(graph, &size);
    if (!d) {
        if (x)
            *x = 0;
        if (y)
            *y = 0;
        return -1;
    }
    return kit_worldmap_graph_route_in(d, size, edge, reverse, u, x, y);
}
