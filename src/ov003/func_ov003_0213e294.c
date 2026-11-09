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

extern G *data_ov003_0213f0a0;
extern void func_ov003_021399a4(s16 *a, s32 n, void *c, void *d);
extern float func_ov003_02139b78(float a, s32 n, void *c);
extern float func_020197cc(float a);
extern void func_ov003_0213dd74(void);
extern void func_ov003_02134d80(void);
extern void func_020cab04(Self *, s32);
extern void func_ov003_02132fc0(s32 x);
extern void func_020cac64(s32 a);
extern void func_ov003_0213b58c(Self *);
extern void func_0201f578(s32, s32);
extern s32 func_02093c6c(s32);
extern void func_020caa84(Self *, s32);

void func_ov003_0213e294(Self *self)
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
    t = data_ov003_0213f0a0->tbl;
    e = (Ed *)((u8 *)(t + 2) + t[0] * 4);
    k = e->c;
    pts = (Pt *)((u8 *)e + t[1] * 8);
    for (;;) {
        data_ov003_0213f0a0->sx[n] = pts[k].x;
        data_ov003_0213f0a0->sy[n] = pts[k].y;
        if (k == e->d) break;
        k++;
        n++;
    }
    func_ov003_021399a4(data_ov003_0213f0a0->sx, n + 1, data_ov003_0213f0a0->tmp, data_ov003_0213f0a0->tabA);
    func_ov003_021399a4(data_ov003_0213f0a0->sy, n + 1, data_ov003_0213f0a0->tmp, data_ov003_0213f0a0->tabB);
    g = data_ov003_0213f0a0;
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
        g = data_ov003_0213f0a0;
        if (g->s100 == 9) {
            u = fn - (float)k / 480.0f;
        } else {
            u = (float)k / 480.0f;
        }
        x = 4096.0f * func_ov003_02139b78(u, n + 1, g->tabA);
        y = 4096.0f * func_ov003_02139b78(u, n + 1, data_ov003_0213f0a0->tabB);
        d = func_020197cc((x - px) * (x - px) + (y - py) * (y - py));
        acc = acc + d;
        px = x;
        py = y;
        if (!(acc - last < 4096.0f)) {
            last = acc;
            data_ov003_0213f0a0->q->x = (s32)x;
            data_ov003_0213f0a0->p->x = data_ov003_0213f0a0->q->x;
            data_ov003_0213f0a0->q->y = (s32)y;
            data_ov003_0213f0a0->p->y = data_ov003_0213f0a0->q->y;
            g = data_ov003_0213f0a0;
            g->s8888 = (g->s8884 * k) / (n * 0x1e0);
            func_ov003_0213dd74();
            func_ov003_02134d80();
            self->fn(1);
            if (flag == 0) {
                flag = 1;
                func_020cab04(self, 0);
                self->fn(0x78);
            }
            if (cnt % 3 == 0) func_ov003_02132fc0(0x8005);
            cnt++;
        }
    }
    k++;
cond:
    if (k < n * 0x1e0) goto body;
    self->fn(0x78);
    func_020cac64(1);
    func_ov003_0213b58c(self);
    func_020cab04(self, 1);
    func_0201f578(4, 4);
    func_020caa84(self, func_02093c6c(5));
}
