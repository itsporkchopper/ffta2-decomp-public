#include "types.h"
typedef struct { s16 a; s16 b; s32 pad; } E;
typedef struct { s32 off; s32 n; } H;
typedef struct { u8 pad[0x7de8]; E *edges; s32 n; s32 res; s32 pad2; u8 idx; } St;
extern St *gWorldMap;
extern u32 func_ov003_0213c4d0(s32 x);
extern u32 func_ov003_0213c4e0(s32 x);
extern BOOL WorldMap_TestReciprocalAreaLink(s32 a, s32 b);
extern void WorldMap_PlaySound(s32 x);
extern void WorldMap_SearchShortestRoute(void);
extern void func_0201de00(void *fn, void *p, s32 sz, s32 a, s32 b, s32 m, s32 off);

s32 WorldMap_FindRoute(H *h, s32 a, s32 b, s32 mode, s32 off) {
    s32 o;
    E *e = (E *)((u8 *)h + 8 + h->off * 4);
    s32 i = 0;
    if (mode == 0) {
        goto c0;
    b0:
        if (func_ov003_0213c4d0(e[i].a) != 0 && func_ov003_0213c4d0(e[i].b) != 0) {
            if (a == e[i].a && b == e[i].b) {
                if (WorldMap_TestReciprocalAreaLink(a, b) != 0) goto done;
            }
            if (b == e[i].a && a == e[i].b) {
                if (WorldMap_TestReciprocalAreaLink(a, b) != 0) goto done;
            }
        }
        i++;
    c0:
        if (i < h->n) goto b0;
        o = 0;
        goto done;
    } else {
        o = off;
        goto c1;
    b1:
        if (func_ov003_0213c4e0(o + e[i].a) != 0 && func_ov003_0213c4e0(o + e[i].b) != 0) {
            if (a == e[i].a && b == e[i].b) goto done;
            if (b == e[i].a && a == e[i].b) goto done;
        }
        i++;
    c1:
        if (i < h->n) goto b1;
    }
done:
    if (i == h->n) {
        gWorldMap->res = 0xffff;
        gWorldMap->edges = e;
        gWorldMap->n = h->n;
        func_0201de00(WorldMap_SearchShortestRoute, (u8 *)gWorldMap + 0xde0, 0x2000, a, b, mode, *(volatile s32 *)&off);
    } else {
        gWorldMap->res = 1;
        gWorldMap->idx = i;
    }
    if (gWorldMap->res != 0xffff) return 1;
    WorldMap_PlaySound(0xa);
    return 0;
}
