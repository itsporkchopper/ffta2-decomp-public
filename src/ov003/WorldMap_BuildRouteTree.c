#include "types.h"
#pragma opt_lifetimes off
typedef struct N { s16 id; u8 b2; u8 flag; struct N *kid[8]; struct N *parent; } N;
typedef struct { s16 a; s16 b; s32 pad; } E;
typedef struct { N nodes[0x200]; s32 x0; s32 cnt; E *edges; s32 ecount; } Pl;
extern u8 *gWorldMap;
extern u32 WorldMap_TestWorldRoutePointFlag(s32 x);
extern u32 WorldMap_TestAreaRouteNodeFlag(s32 x);
extern u32 WorldMap_IsRouteEdgePassable(s32 a, s32 b, s32 c, s32 d);
extern s32 WorldMap_BuildRouteTree(s32 t, s32 end, N *par, s32 mode, s32 off, s32 extra);

#define NEWNODE(NODE, IDX, OTHER, L1, L2, L3, L4) \
    { \
        NODE = &pool->nodes[pool->cnt]; \
        k = 0; \
        goto L1; \
    L2: \
        NODE->kid[k] = 0; \
        k++; \
    L1: \
        if (k < 8) goto L2; \
        NODE->flag = 0; \
        pool->cnt++; \
        NODE->parent = par; \
        k = 0; \
        goto L3; \
    L4: \
        if (par->kid[k] == 0) { par->kid[k] = NODE; goto L5_##L1; } \
        k++; \
    L3: \
        if (k < 8) goto L4; \
    L5_##L1: \
        NODE->b2 = 0xff; \
        NODE->id = IDX; \
        if (end == OTHER) { \
            NODE->flag = 1; \
            return 1; \
        } \
        WorldMap_BuildRouteTree(OTHER, end, NODE, mode, off, extra); \
    }

s32 WorldMap_BuildRouteTree(s32 t, s32 end, N *par, s32 mode, s32 off, s32 extra) {
    s32 ok;
    Pl *pool = (Pl *)(gWorldMap + 0x2de0);
    E *e = pool->edges;
    s32 n = pool->ecount;
    s32 i = 0;
    s32 k;
    N *p;
    goto cond;
body:
    {
        p = par;
        goto pc;
    pb:
        if (p->id == i) goto pd;
        p = p->parent;
    pc:
        if (p != 0) goto pb;
    pd:
        if (p != 0) goto next;
        ok = 0;
        if (mode == 0) {
            if (WorldMap_TestWorldRoutePointFlag(e[i].a) != 0) {
                if (WorldMap_TestWorldRoutePointFlag(e[i].b) != 0) ok = 1;
            }
        } else {
            if (WorldMap_TestAreaRouteNodeFlag(off + e[i].a) != 0) {
                if (WorldMap_TestAreaRouteNodeFlag(off + e[i].b) != 0) ok = 1;
            }
        }
        if (ok == 0) goto next;
        if (t == e[i].a && WorldMap_IsRouteEdgePassable(t, e[i].b, mode, extra) != 0) {
            NEWNODE(p, i, e[i].b, a1, a2, a3, a4)
        } else if (t == e[i].b && WorldMap_IsRouteEdgePassable(t, e[i].a, mode, extra) != 0) {
            NEWNODE(p, i, e[i].a, b1, b2, b3, b4)
        }
    }
next:
    i++;
cond:
    if (i < n) goto body;
    return 0;
}
