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
extern G *gWorldMap;
extern void func_ov003_02139e78(u32 *a, u32 b, u32 c);
extern void WorldMap_ComputeCubicSpline(void *a, s32 b, void *c, void *d);
extern float WorldMap_EvalCubicSpline(float a, s32 b, void *c);
extern s32 WorldMap_GetDirectionSequence(float a, float b, float c, float d);
extern void WorldMap_ResetNodeEntryPositions(s32 a);
extern void WorldMap_PlaySound(u32 a);
extern void func_ov003_021337f4(u32 a, u32 b);
extern u32 func_ov003_0213a170(u32 *a, s32 b, s32 c);
extern u32 func_ov003_0213d2dc(void);
extern float _fsqrt(float a);
extern float _fdiv(float a, float b);
extern s32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern void SaveData_SetByteVariable(u32 a, u32 b);

u32 WorldMap_TravelAreaRoute(u32 *a, s32 *hdr, s32 *base, s32 cur, s32 unused, u32 add)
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
        sg = &segs[gWorldMap->seq[i]];
        j = 0;
        gWorldMap->n = 0;
        if (sg->h0 == cur) {
            k = sg->h4;
            for (;;) {
                gWorldMap->sx[j] = pts[k].x;
                gWorldMap->sy[j] = pts[k].y;
                if (k == sg->h6) break;
                j++;
                k++;
            }
            gWorldMap->n = j + 1;
            cur = sg->h2;
        } else if (sg->h2 == cur) {
            k = sg->h6;
            for (;;) {
                gWorldMap->sx[j] = pts[k].x;
                gWorldMap->sy[j] = pts[k].y;
                if (k == sg->h4) break;
                j++;
                k--;
            }
            gWorldMap->n = j + 1;
            cur = sg->h0;
        }
        WorldMap_ComputeCubicSpline(gWorldMap->sx, gWorldMap->n, gWorldMap->tmp, gWorldMap->tabA);
        WorldMap_ComputeCubicSpline(gWorldMap->sy, gWorldMap->n, gWorldMap->tmp, gWorldMap->tabB);
        g = gWorldMap;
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
            fx = 4096.0f * WorldMap_EvalCubicSpline(t, gWorldMap->n, gWorldMap->tabA);
            fy = 4096.0f * WorldMap_EvalCubicSpline(t, gWorldMap->n, gWorldMap->tabB);
            d = _fsqrt((fx - px) * (fx - px) + (fy - py) * (fy - py));
            acc = acc + d;
            px = fx;
            py = fy;
            if (!(acc - last < 4096.0f)) {
                Q *q;
                s32 r4;
                last = acc;
                gWorldMap->w2d8 = WorldMap_GetDirectionSequence(fx, fy, lx, ly);
                lx = fx;
                ly = fy;
                q = gWorldMap->p1c4;
                q->w4 = (s32)fx;
                q->w8 = (s32)fy;
                r4 = Pad_GetPressed();
                if ((Touch_GetFlags() & 2) != 0) r4 = 2;
                if ((r4 & 2) != 0) {
                    WorldMap_PlaySound(4);
                    flag = 1;
                }
                ((void (*)(u32))a[3])(1);
            }
            j++;
        }
jcond:
        if (j < cm * 0xf0) goto jbody;
        c4 = cur + add;
        gWorldMap->p1c4->w48 = gWorldMap->ents[cur].w24;
        gWorldMap->s106 = cur;
        SaveData_SetByteVariable(0x15, c4 & 0xff);
        WorldMap_ResetNodeEntryPositions(gWorldMap->s106);
        v = gWorldMap->b244[cur];
        if (v == 0) v = gWorldMap->ents[cur].kind;
        if (v != 0xa && v != 0xb) func_ov003_021337f4(c4, 1);
        if ((func_ov003_0213a170(a, cur, 0) & 1) != 0) {
            return func_ov003_0213d2dc();
        }
        if (flag != 0) {
            gWorldMap->s10c = gWorldMap->s106;
            gWorldMap->s108 = gWorldMap->s106;
            gWorldMap->s10a = -1;
            return 0;
        }
        i++;
    }
icond:
    if (i < gWorldMap->cnt) goto ibody;
    return 0;
}
