/* The world map's data files: the area lookup maps (worldmap/world_mini.bin,
 * worldmap/mini_world_mini.bin) and the route graphs (worldmap/World.bin,
 * worldmap/ship_line.bin, worldmap/AREA_%02d_%s.bin). None of them is a
 * picture: the pictures they go with (World_gra, Map_under, the area
 * .tex files, node_gra.bin, the kakusi patches, the .plt palettes) are in
 * kit_assets.h. Sources are src/ov003 unless another is named.
 *
 * Standalone, like the rest of the kit: a ROM in (kit_open), plain structs
 * out. Files are read whole with romfs_read on first use and read again
 * after another kit_open (kit_open_count); the kit hands out no pointers
 * into them. Every call returns 0 (or a value) on success and -1 on a bad
 * argument or malformed data, with every output zeroed; every offset is
 * checked against the file's size, so nothing is read outside it. The
 * *_in functions do the same reads over bytes the caller holds (a copy, a
 * truncated or edited file), for tests and tools.
 *
 * Not here: event/shadow_alpha.ntft / .ntfp. The only code that names
 * those paths is gGraphicsShadowAlphaAllocationResources (src/main/
 * GraphicsShadowAlphaAllocationResources.c:16-19: path, TextureHeap_Alloc /
 * PaletteHeap_Alloc, kind), and no relocation in config/usa/arm9/relocs.txt
 * targets that table (0x02119c58), so their reader and layout are not
 * established. */
#ifndef PORT_KIT_WORLDMAP_H
#define PORT_KIT_WORLDMAP_H

/* ------------------------------------------------- area lookup maps */

/* Which pixel of a map belongs to which area. world_mini.bin is the world
 * map's (opened WorldMap_Init.c:171, kept as worldMiniData :194, read by
 * WorldMap_GetAreaAt.c:4-18 with the cursor position in map pixels,
 * WorldMap_UpdateCursorArea.c:9); mini_world_mini.bin the territory mini
 * map's (ov006 WorldMapMiniRuntime.c:1247-1248, read by
 * WorldMapMini_GetAreaAt :1491-1506, from the cursor at :1637). Those are
 * the only readers in src/ (searched by field name and by views of state
 * offset 0xd4 / 0x108; every ov003 and ov006 function has source): no
 * reader draws them, and no palette is paired with them.
 *
 * Layout (WorldMap_GetAreaAt.c:2; WorldMapMiniRuntime.c:1475-1483):
 *   s16 width at 0, s16 height at 2 (in cells; a cell is 2 x 2 map pixels),
 *   s16 split x at 4 (in cells), 2 bytes no reader in src/ reads,
 *   u8 left area ids[16] at 8, u8 right area ids[16] at 0x18,
 *   4-bit cells from 0x28: cell (cx, cy) is byte (cy * width) / 2 + cx / 2,
 *   the low nibble for even cx, the high for odd. */
enum { KIT_WORLDMAP_LOOKUP_WORLD, KIT_WORLDMAP_LOOKUP_MINI, KIT_WORLDMAP_LOOKUPS };

typedef struct {
    int width, height;        /* cells; the map is 2 * width x 2 * height pixels */
    int split_x;              /* cells with x < split_x take LEFT's ids, the others RIGHT's */
    int left[16], right[16];  /* area id of each 4-bit cell value */
    unsigned int cell_bytes;  /* bytes from 0x28 the cells use: the highest byte index + 1 */
    unsigned int size;        /* file bytes */
} KitWorldLookup;

/* "worldmap/world_mini.bin" (WorldMapResourceNames.c:54),
 * "worldmap/mini_world_mini.bin" (ov006 WorldMapMiniRuntime.c:65), or NULL. */
const char *kit_worldmap_lookup_path(int which);
/* The header of lookup WHICH. Fails when width or height is not positive
 * or the cells run past the file. */
int kit_worldmap_lookup(int which, KitWorldLookup *out);
/* The area at map pixel X, Y, as the game's GetAreaAt: 0 when X or Y is
 * negative or not below 2 * width (2 * height); otherwise the cell value v
 * of (X / 2, Y / 2) and the id LEFT[v] when X / 2 < split_x, else RIGHT[v].
 * 0-255; -1 for a bad WHICH or file. */
int kit_worldmap_area_at(int which, int x, int y);

/* The same over SIZE bytes of a lookup file at D. */
int kit_worldmap_lookup_in(const unsigned char *d, unsigned int size, KitWorldLookup *out);
int kit_worldmap_area_at_in(const unsigned char *d, unsigned int size, int x, int y);

/* ------------------------------------------------------ route graphs */

/* Nodes joined by edges, each edge drawn along a run of route points.
 * Three files share the layout:
 *   World.bin: the world map's areas (WorldMap_Init.c:172, worldPointData
 *     :195): node n is area n + 1's point (gWorldMapAreaPointIndices,
 *     WorldMapAreaIndexTables.c:3-7; WorldMap_EnterAreaView.c:48-50), in
 *     world map pixels (the cursor goes there, WorldMap_MoveCursorToArea.c:8-12;
 *     WorldMap_UpdateCursorArea.c:9 looks pixels up in world_mini.bin);
 *     route search WorldMap_FindRoute (WorldMap_Main.c:125), travel
 *     WorldMap_TravelWorldRoute.c:50-89.
 *   AREA_%02d_%s.bin: one area's places (WorldMap_LoadAreaMap.c:127-131):
 *     node i is table-9 node firstNodeId + i of the area's table-8 range
 *     (:133-135, :180-182, the positions given to the node effects at
 *     :241-242 as x << 12); route search WorldMap_RunAreaMap.c:250, travel
 *     WorldMap_TravelAreaRoute.c:34-35 (via :253). How these positions map
 *     onto the area's .tex picture is not established here.
 *   ship_line.bin: the ship crossing (WorldMap_Init.c:174, shipLineData
 *     :200, opened only when EventScript_GetWorldMapShipLineTravelMode() is
 *     nonzero, :173). WorldMap_ShipLineTravelTask.c:41-50 reads the two
 *     counts, edge 0's first and last point and the route points; no code
 *     found reads its nodes or edge 0's endpoints.
 *
 * Layout (WorldMap_FindRoute.c:2, :13; WorldMap_TravelWorldRoute.c:7,
 * :53-54; WorldMap_TravelAreaRoute.c:7, :34-35):
 *   s32 node count N at 0, s32 edge count E at 4,
 *   N nodes {s16 x, y} from 8,
 *   E edges {s16 node a, node b, first point, last point} from 8 + 4N,
 *   route points {s16 x, y} from 8 + 4N + 8E to the end of the file (no
 *   count is stored; the kit counts the whole 4-byte points left).
 * Edges are undirected: the search matches a-b and b-a
 * (WorldMap_FindRoute.c:18-23, :36-37). The kit accepts a file only when
 * both counts are non-negative, the tables fit, and every edge has both
 * nodes below N, 0 <= first <= last < the point count, and at most 32
 * points. The 32 is a kit rule taken from the game's buffers (it copies an
 * edge's points into splinePointX/Y[32], include/world_map_state.h:216-217;
 * WorldMap_TravelWorldRoute.c:64-80); the game itself checks nothing. */
enum {
    KIT_WORLDMAP_GRAPH_WORLD = -1,   /* World.bin; graphs 1-20 are the AREA files */
    KIT_WORLDMAP_GRAPH_SHIP = -2,    /* ship_line.bin */
    KIT_WORLDMAP_AREA_FILES = 21,    /* gWorldMapAreaFileNames, WorldMap_LoadAreaMap.c:385-407; area 0 ("NONE") has no file */
    KIT_WORLDMAP_ROUTE_MAX = 32,     /* points of one edge */
};

typedef struct {
    int nodes, edges;
    int points;          /* route points */
    unsigned int size;   /* file bytes */
} KitWorldGraph;

typedef struct {
    int x, y;
} KitWorldPoint;

typedef struct {
    int a, b;            /* node indices */
    int first, last;     /* route point indices, inclusive */
} KitWorldEdge;

/* "worldmap/World.bin", "worldmap/ship_line.bin" (WorldMapResourceNames.c:55-56)
 * or "worldmap/AREA_%02d_%s.bin" (:62) with gWorldMapAreaFileNames[area]
 * (WorldMap_LoadAreaMap.c:127; the names WorldMapAreaFileSuffixes.c:1-42)
 * for area 1-20; NULL otherwise. */
const char *kit_worldmap_graph_path(int graph);
int kit_worldmap_graph(int graph, KitWorldGraph *out);
int kit_worldmap_graph_node(int graph, int i, KitWorldPoint *out);
int kit_worldmap_graph_edge(int graph, int i, KitWorldEdge *out);
int kit_worldmap_graph_point(int graph, int i, KitWorldPoint *out);
/* The position at U along edge EDGE as the game moves the marker: the
 * edge's points first..last (REVERSE 0) or last..first (REVERSE 1, the
 * game's order when leaving from node b, WorldMap_TravelWorldRoute.c:63-87),
 * x and y each through WorldMap_ComputeCubicSpline (a natural cubic spline
 * over the point index, WorldMap_ComputeCubicSpline.c:9-61) and
 * WorldMap_EvalCubicSpline (WorldMap_EvalCubicSpline.c:7-19), in float.
 * U runs 0 .. points - 1 (the game steps k / 240 on the world and area
 * maps, WorldMap_TravelWorldRoute.c:103; k / 480 on the ship line,
 * WorldMap_ShipLineTravelTask.c:74-76); outside it the end pieces are
 * extended, as the game's evaluator does. In map pixels (the game scales
 * by 4096 to fx12). Fails for an edge of fewer than 2 points (the game's
 * evaluator would read before its table, WorldMap_EvalCubicSpline.c:9-15),
 * REVERSE other than 0 or 1, or U not finite or outside +-65536 (a kit
 * bound, so the float-to-int conversion is defined). What is verified is
 * the two source functions ported statement for statement in IEEE single
 * precision without fused multiply-adds, bit-equal to the test's Python
 * emulation; nothing compares it with the running game's soft-float
 * routines. */
int kit_worldmap_graph_route(int graph, int edge, int reverse, float u, float *x, float *y);

/* The World.bin node (point) of AREA: gWorldMapAreaPointIndices
 * (WorldMapAreaIndexTables.c:3-7), area - 1 for 1-20; -1 otherwise.
 * (Not kit_assets.h's kit_worldmap_node_area, which maps a table-9 node
 * to its area.) */
int kit_worldmap_area_point(int area);

/* The same over SIZE bytes of a graph file at D. */
int kit_worldmap_graph_in(const unsigned char *d, unsigned int size, KitWorldGraph *out);
int kit_worldmap_graph_node_in(const unsigned char *d, unsigned int size, int i, KitWorldPoint *out);
int kit_worldmap_graph_edge_in(const unsigned char *d, unsigned int size, int i, KitWorldEdge *out);
int kit_worldmap_graph_point_in(const unsigned char *d, unsigned int size, int i, KitWorldPoint *out);
int kit_worldmap_graph_route_in(const unsigned char *d, unsigned int size, int edge, int reverse, float u, float *x,
                                float *y);

#endif
