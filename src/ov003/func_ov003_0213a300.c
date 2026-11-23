#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
#include "types.h"

typedef struct Seg { s16 h0, h2, h4, h6; } Seg;
typedef struct Pt { s16 x, y; } Pt;
typedef struct E { u8 pad[0x14]; s32 kind; u8 pad2[0x24 - 0x18]; s32 w24; u8 pad3[0x30 - 0x28]; } E;
typedef struct E2 { s32 w; u8 pad[0x2c]; } E2;
typedef struct Q { u32 w0; s32 w4; s32 w8; u8 pad[0x48 - 0xc]; s32 w48; } Q;
typedef struct G {
    u8 p0[0x106]; s16 s106; s16 s108; s16 s10a; s16 s10c;
    u8 p1[0x1c4 - 0x10e]; Q *p1c4;
    u8 p2[0x244 - 0x1c8]; s8 b244[0x2d8 - 0x244]; s32 w2d8;
    u8 p3[0x7df0 - 0x2dc]; s32 cnt; u8 p4[4]; u8 seq[0x7e38 - 0x7df8];
    s16 sx[32]; s16 sy[32]; u8 tmp[0x7f3c - 0x7eb8]; u8 tabA[0x814c - 0x7f3c];
    u8 tabB[0x835c - 0x814c]; s32 n; E *ents;
} G;
extern G *data_ov003_0213f0a0;
extern void func_ov003_02139e78(u32 *a, u32 b, u32 c);
extern void func_ov003_021399a4(void *a, s32 b, void *c, void *d);
extern float func_ov003_02139b78(float a, s32 b, void *c);
extern s32 func_ov003_02139c14(float a, float b, float c, float d);
extern void func_ov003_02139924(s32 a);
extern void func_ov003_02132fc0(u32 a);
extern void func_ov003_021337f4(u32 a, u32 b);
extern u32 func_ov003_0213a170(u32 *a, s32 b, s32 c);
extern u32 func_ov003_0213d2dc(void);
extern float func_020197cc(float a);
extern float _fdiv(float a, float b);
extern s32 func_0201ead8(void);
extern u32 func_020ca450(void);
extern void func_020d0c78(u32 a, u32 b);

u32 func_ov003_0213a300(u32 *a, s32 *hdr, s32 *base, s32 cur, s32 unused, u32 add)
{
    s32 i;
    Seg *segs;
    float lx, ly, last;
    s32 flag = 0;
    s32 j;
    Pt *pts;
    segs = (Seg *)(base + hdr[0]);
    pts = (Pt *)(segs + hdr[1]);
    i = 0;
    goto icond;
ibody:
    {
        s32 cm;
        s32 k;
        Seg *sg;
        G *g;
        float px, py, acc;
        s32 v;
        s32 c4;
        func_ov003_02139e78(a, 7, 0);
        sg = &segs[data_ov003_0213f0a0->seq[i]];
        j = 0;
        data_ov003_0213f0a0->n = 0;
        if (sg->h0 == cur) {
            k = sg->h4;
            for (;;) {
                data_ov003_0213f0a0->sx[j] = pts[k].x;
                data_ov003_0213f0a0->sy[j] = pts[k].y;
                if (k == sg->h6) break;
                j++;
                k++;
            }
            data_ov003_0213f0a0->n = j + 1;
            cur = sg->h2;
        } else if (sg->h2 == cur) {
            k = sg->h6;
            for (;;) {
                data_ov003_0213f0a0->sx[j] = pts[k].x;
                data_ov003_0213f0a0->sy[j] = pts[k].y;
                if (k == sg->h4) break;
                j++;
                k--;
            }
            data_ov003_0213f0a0->n = j + 1;
            cur = sg->h0;
        }
        func_ov003_021399a4(data_ov003_0213f0a0->sx, data_ov003_0213f0a0->n, data_ov003_0213f0a0->tmp, data_ov003_0213f0a0->tabA);
        func_ov003_021399a4(data_ov003_0213f0a0->sy, data_ov003_0213f0a0->n, data_ov003_0213f0a0->tmp, data_ov003_0213f0a0->tabB);
        g = data_ov003_0213f0a0;
        acc = 0;
        last = 0;
        cm = g->n - 1;
        px = 4096.0f * (float)g->sx[0];
        lx = px;
        py = 4096.0f * (float)g->sy[0];
        ly = py;
        { Q *q = g->p1c4; E2 *e2 = &((E2 *)((s32)g->ents + 0x24))[cur]; s32 old = q->w48; s32 w = e2->w; if (old < w) q->w48 = w; }
        j = 1;
        goto jcond;
jbody:
        {
            float t, fx, fy, d;
            t = _fdiv((float)j, 240.0f);
            fx = 4096.0f * func_ov003_02139b78(t, data_ov003_0213f0a0->n, data_ov003_0213f0a0->tabA);
            fy = 4096.0f * func_ov003_02139b78(t, data_ov003_0213f0a0->n, data_ov003_0213f0a0->tabB);
            d = func_020197cc((fx - px) * (fx - px) + (fy - py) * (fy - py));
            acc = acc + d;
            px = fx;
            py = fy;
            if (!(acc - last < 4096.0f)) {
                Q *q;
                s32 r4;
                last = acc;
                data_ov003_0213f0a0->w2d8 = func_ov003_02139c14(fx, fy, lx, ly);
                lx = fx;
                ly = fy;
                q = data_ov003_0213f0a0->p1c4;
                q->w4 = (s32)fx;
                q->w8 = (s32)fy;
                r4 = func_0201ead8();
                if ((func_020ca450() & 2) != 0) r4 = 2;
                if ((r4 & 2) != 0) {
                    func_ov003_02132fc0(4);
                    flag = 1;
                }
                ((void (*)(u32))a[3])(1);
            }
            j++;
        }
jcond:
        if (j < cm * 0xf0) goto jbody;
        c4 = cur + add;
        data_ov003_0213f0a0->p1c4->w48 = data_ov003_0213f0a0->ents[cur].w24;
        data_ov003_0213f0a0->s106 = cur;
        func_020d0c78(0x15, c4 & 0xff);
        func_ov003_02139924(data_ov003_0213f0a0->s106);
        v = data_ov003_0213f0a0->b244[cur];
        if (v == 0) v = data_ov003_0213f0a0->ents[cur].kind;
        if (v != 0xa && v != 0xb) func_ov003_021337f4(c4, 1);
        if ((func_ov003_0213a170(a, cur, 0) & 1) != 0) {
            return func_ov003_0213d2dc();
        }
        if (flag != 0) {
            data_ov003_0213f0a0->s10c = data_ov003_0213f0a0->s106;
            data_ov003_0213f0a0->s108 = data_ov003_0213f0a0->s106;
            data_ov003_0213f0a0->s10a = -1;
            return 0;
        }
        i++;
    }
icond:
    if (i < data_ov003_0213f0a0->cnt) goto ibody;
    return 0;
}
