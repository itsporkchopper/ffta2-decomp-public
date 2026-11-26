#pragma opt_rotateloops off
#pragma opt_lifetimes off
#include "types.h"
typedef enum { K_MIN=(-2147483647-1), K_MAX=2147483647 } K;
typedef struct N { s16 id; u8 b2; u8 flag; struct N *kid[8]; struct N *parent; } N;
typedef struct { s16 a; s16 b; s32 pad; } E;
typedef struct { N nodes[0x200]; N *root; s32 cnt; E *edges; s32 ecount; } Pl;
extern u8 *gWorldMap;
extern u32 WorldMap_TestWorldRoutePointFlag(s32 x);
extern u32 WorldMap_TestAreaRouteNodeFlag(s32 x);
extern u32 WorldMap_IsRouteEdgePassable(s32 a, s32 b, s32 c, s32 d);
extern s32 WorldMap_BuildRouteTree(s32 t, s32 end, N *par, s32 mode, s32 off, s32 extra);
extern void WorldMap_SelectShortestRoute(N *n, s32 arg);

void WorldMap_SearchShortestRoute(s32 a0, s32 a1, s32 mode, s32 off) {
    Pl *pool;
    E *e;
    K k;
    s32 ok;
    signed long i;
    s32 n;
    N *p;
    pool = (Pl *)(gWorldMap + 0x2de0);
    e = pool->edges;
    n = pool->ecount;
    pool->root = &pool->nodes[0];
    pool->nodes[0].parent = 0;
    pool->nodes[0].flag = 0;
    pool->nodes[0].b2 = 0xff;
    pool->nodes[0].id = -1;
    k = 0;
    goto rc;
rb:
    pool->nodes[0].kid[k] = 0;
    k++;
rc:
    if (k < 8) goto rb;
    pool->cnt = 1;
    i = 0;
    goto mc;
mb:
    ok = 0;
    if (mode == 0) {
        if (WorldMap_TestWorldRoutePointFlag(e[i].a) != 0) {
            if (WorldMap_TestWorldRoutePointFlag(e[i].b) != 0) ok = 1;
        }
    } else {
        if (WorldMap_TestAreaRouteNodeFlag((s32)((u32)off + (u32)e[i].a)) != 0) {
            if (WorldMap_TestAreaRouteNodeFlag((s32)((u32)off + (u32)e[i].b)) != 0) ok = 1;
        }
    }
    if (ok == 0) goto next;
    if (WorldMap_IsRouteEdgePassable(e[i].a, e[i].b, mode, -1) == 0) goto next;
    if (a0 == e[i].a) {
        {
            p = &pool->nodes[pool->cnt];
            k = 0;
            goto node_a_cond;
        a2:
            p->kid[k] = 0;
            k++;
        node_a_cond:
            if (k < 8) goto a2;
            p->parent = 0;
            p->flag = 0;
            pool->cnt = (s32)((u32)pool->cnt + 1u);
            p->b2 = e[i].b;
            p->id = i;
            k = 0;
            goto a3;
        a4:
            if (pool->nodes[0].kid[k] == 0) { pool->nodes[0].kid[k] = p; goto next; }
            k++;
        a3:
            if (!(k < 8)) goto next; goto a4;
        }
    } else if (a0 == e[i].b) {
        {
            p = &pool->nodes[pool->cnt];
            k = 0;
            goto b1;
        b2:
            p->kid[k] = 0;
            k++;
        b1:
            if (k < 8) goto b2;
            p->parent = 0;
            p->flag = 0;
            pool->cnt = (s32)((u32)pool->cnt + 1u);
            p->b2 = e[i].a;
            p->id = i;
            k = 0;
            goto b3;
        b4:
            if (pool->nodes[0].kid[k] == 0) { pool->nodes[0].kid[k] = p; goto next; }
            k++;
        b3:
            if (k < 8) goto b4;
        }
    }
next:
    i++;
mc:
    if (i < n) goto mb;
    k = 0;
    goto empty_cond;
empty_body:
    k++;
empty_cond:
    if (k < 8) goto empty_body;
    k = 0;
    goto f1;
f0:
    if (pool->nodes[0].kid[k] != 0) {
        WorldMap_BuildRouteTree(pool->nodes[0].kid[k]->b2, a1, pool->nodes[0].kid[k], mode, off, a1);
    }
    k++;
f1:
    if (k < 8) goto f0;
    k = 0;
    goto g1;
g0:
    if (pool->nodes[0].kid[k] != 0) {
        *(volatile s32 *)(gWorldMap + 0x7df4) = 1;
        gWorldMap[0x7e18] = pool->nodes[0].kid[k]->id;
        WorldMap_SelectShortestRoute(pool->nodes[0].kid[k], a1);
    }
    k++;
g1:
    if (k < 8) goto g0;
}
