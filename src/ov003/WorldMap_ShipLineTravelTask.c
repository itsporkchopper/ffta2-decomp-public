#include "types.h"
#pragma opt_lifetimes off
#pragma opt_loop_invariants off

typedef struct Ed { s16 a, b, c, d; } Ed;
typedef struct Pt { s16 x, y; } Pt;
typedef struct Q { u32 w0; s32 x; s32 y; } Q;
typedef struct G {
    u8 p0[0xe4]; s32 *tbl;
    u8 p1[0x100 - 0xe8]; s16 s100;
    u8 p2[0x1bc - 0x102]; Q *p; Q *q;
    u8 p3[0x7e38 - 0x1c4];
    s16 sx[32]; s16 sy[32]; u8 tmp[0x7f3c - 0x7eb8]; u8 tabA[0x814c - 0x7f3c];
    u8 tabB[0x8884 - 0x814c]; s16 s8884; u8 p4[2]; s16 s8888;
} G;
typedef struct { u8 pad[0xc]; void (*fn)(s32); } Self;

extern G *gWorldMap;
extern void WorldMap_ComputeCubicSpline(s16 *a, s32 n, void *c, void *d);
extern float WorldMap_EvalCubicSpline(float a, s32 n, void *c);
extern float _fsqrt(float a);
extern void WorldMap_ClampScrollOffsetToCursorX(void);
extern void WorldMap_ClampScrollOffset(void);
extern void func_020cab04(Self *, s32);
extern void WorldMap_PlaySound(s32 x);
extern void func_020cac64(s32 a);
extern void WorldMap_UpdateAuctionState(Self *);
extern void func_0201f578(s32, s32);
extern s32 func_02093c6c(s32);
extern void func_020caa84(Self *, s32);

void WorldMap_ShipLineTravelTask(Self *self)
{
    s32 *t;
    Ed *e;
    Pt *pts;
    s32 k;
    s32 n;
    float acc;
    s32 flag;
    float last;
    float px;
    float py;
    float fn;
    s32 cnt;
    G *g;

    n = 0;
    t = gWorldMap->tbl;
    e = (Ed *)((u8 *)(t + 2) + t[0] * 4);
    k = e->c;
    pts = (Pt *)((u8 *)e + t[1] * 8);
    for (;;) {
        gWorldMap->sx[n] = pts[k].x;
        gWorldMap->sy[n] = pts[k].y;
        if (k == e->d) break;
        k++;
        n++;
    }
    WorldMap_ComputeCubicSpline(gWorldMap->sx, n + 1, gWorldMap->tmp, gWorldMap->tabA);
    WorldMap_ComputeCubicSpline(gWorldMap->sy, n + 1, gWorldMap->tmp, gWorldMap->tabB);
    g = gWorldMap;
    acc = 0;
    last = 0;
    if (g->s100 == 9) {
        px = 4096.0f * (float)g->sx[n];
        py = 4096.0f * (float)g->sy[n];
    } else {
        px = 4096.0f * (float)g->sx[0];
        py = 4096.0f * (float)g->sy[0];
    }
    cnt = 0;
    flag = 0;
    fn = (float)n;
    k = 1;
    goto cond;
body:
    {
        float u, x, y, d;
        g = gWorldMap;
        if (g->s100 == 9) {
            u = fn - (float)k / 480.0f;
        } else {
            u = (float)k / 480.0f;
        }
        x = 4096.0f * WorldMap_EvalCubicSpline(u, n + 1, g->tabA);
        y = 4096.0f * WorldMap_EvalCubicSpline(u, n + 1, gWorldMap->tabB);
        d = _fsqrt((x - px) * (x - px) + (y - py) * (y - py));
        acc = acc + d;
        px = x;
        py = y;
        if (!(acc - last < 4096.0f)) {
            last = acc;
            gWorldMap->q->x = (s32)x;
            gWorldMap->p->x = gWorldMap->q->x;
            gWorldMap->q->y = (s32)y;
            gWorldMap->p->y = gWorldMap->q->y;
            g = gWorldMap;
            g->s8888 = (g->s8884 * k) / (n * 0x1e0);
            WorldMap_ClampScrollOffsetToCursorX();
            WorldMap_ClampScrollOffset();
            self->fn(1);
            if (flag == 0) {
                flag = 1;
                func_020cab04(self, 0);
                self->fn(0x78);
            }
            if (cnt % 3 == 0) WorldMap_PlaySound(0x8005);
            cnt++;
        }
    }
    k++;
cond:
    if (k < n * 0x1e0) goto body;
    self->fn(0x78);
    func_020cac64(1);
    WorldMap_UpdateAuctionState(self);
    func_020cab04(self, 1);
    func_0201f578(4, 4);
    func_020caa84(self, func_02093c6c(5));
}
