#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
#include "types.h"
typedef struct { s16 a; s16 b; s16 c; s16 d; } Ed;
typedef struct { s16 x; s16 y; } Pt;
typedef struct { u8 pad0; u8 first; u8 last; u8 pad3[5]; } A8;
typedef struct { u8 pad[3]; u8 link; u8 pad2[20]; } B18;
typedef struct { void *p0; void *p1; void *p2; void (*fn)(s32); } Ctx;
extern u8 *gWorldMap;
extern s8 gWorldMapAreaPointIndices[];
extern s32 SaveData_GetByteVariable(s32 x);
extern void SaveData_SetByteVariable(s32 a, s32 b);
extern void func_ov003_02139e78(Ctx *c, s32 a, s32 b);
extern void WorldMap_ComputeCubicSpline(s16 *a, s32 n, void *scratch, void *table);
extern float WorldMap_EvalCubicSpline(float u, s32 n, s16 *arr);
extern s32 WorldMap_GetDirectionSequence(float x, float y, float px, float py);
extern float _fsqrt(float x);
extern s32 Pad_GetPressed(void);
extern u32 Touch_GetFlags(void);
extern void WorldMap_PlaySound(s32 x);
extern void func_020ef480(void);
extern void WorldMap_BuildAreaJumpList(void);
extern void WorldMap_UpdateAuctionState(Ctx *c);
extern void WorldMap_ResetMarkerToCurrentArea(void);

#define G gWorldMap
#define W(o) (*(s32 *)(G + (o)))

BOOL WorldMap_TravelWorldRoute(Ctx *ctx) {
    s32 n;
    float y;
    float x;
    s32 k;
    Pt *pts;
    float px;
    float py;
    float acc;
    s32 curOther;
    s32 cur;
    signed long t;
    u8 *base1;
    float pcx;
    float pcy;
    float last;
    s32 done;
    u32 *tbl;
    s32 r1;
    Ed *e;
    cur = SaveData_GetByteVariable(0x16);
    tbl = *(u32 **)(G + 0xd8);
    done = 0;
    t = 0;
    base1 = (u8 *)(tbl + 2) + tbl[0] * 4;
    pts = (Pt *)(base1 + tbl[1] * 8);
    cur = gWorldMapAreaPointIndices[cur];
    goto oc;
ob:
    {
        func_ov003_02139e78(ctx, 10, 0);
        k = 0;
        e = (Ed *)base1 + G[0x7df8 + t];
        W(0x835c) = k;
        if (e->a == cur) {
            r1 = e->c;
            for (;;) {
                *(s16 *)(G + 0x7e38 + k * 2) = pts[r1].x;
                *(s16 *)(G + 0x7e78 + k * 2) = pts[r1].y;
                if (r1 == e->d) break;
                k++;
                r1++;
            }
            W(0x835c) = k + 1;
            cur = e->b;
            curOther = e->a;
        } else if (e->b == cur) {
            r1 = e->d;
            for (;;) {
                *(s16 *)(G + 0x7e38 + k * 2) = pts[r1].x;
                *(s16 *)(G + 0x7e78 + k * 2) = pts[r1].y;
                if (r1 == e->c) break;
                k++;
                r1--;
            }
            W(0x835c) = k + 1;
            cur = e->a;
            curOther = e->b;
        }
        WorldMap_ComputeCubicSpline((s16 *)(G + 0x7e38), W(0x835c), G + 0x7eb8, G + 0x7f3c);
        WorldMap_ComputeCubicSpline((s16 *)(G + 0x7e78), W(0x835c), G + 0x7eb8, G + 0x814c);
        acc = 0;
        last = acc;
        n = W(0x835c) - 1;
        px = 4096.0f * (float)*(s16 *)(G + 0x7e38);
        pcx = px;
        py = 4096.0f * (float)*(s16 *)(G + 0x7e78);
        pcy = py;
        k = 1;
        goto mc;
mb:
        {
            float u;
            float dist;
            u = (float)k / 240.0f;
            x = 4096.0f * WorldMap_EvalCubicSpline(u, W(0x835c), (s16 *)(G + 0x7f3c));
            y = 4096.0f * WorldMap_EvalCubicSpline(u, W(0x835c), (s16 *)(G + 0x814c));
            dist = _fsqrt((x - px) * (x - px) + (y - py) * (y - py));
            acc = acc + dist;
            px = x;
            py = y;
            if (!(acc - last < 4096.0f)) {
                s32 r;
                last = acc;
                W(0x2d8) = WorldMap_GetDirectionSequence(x, y, pcx, pcy);
                pcx = x;
                pcy = y;
                *(s32 *)(*(u8 **)(G + 0x1c0) + 4) = (s32)x;
                *(s32 *)(*(u8 **)(G + 0x1c0) + 8) = (s32)y;
                r = Pad_GetPressed();
                if (Touch_GetFlags() & 2) r = 2;
                if (r & 2) {
                    WorldMap_PlaySound(4);
                    done = 1;
                }
                ctx->fn(1);
            }
        }
        k++;
mc:
        if (k < n * 0xf0) goto mb;
        {
            s32 t1 = cur + 1;
            B18 *b18;
            s32 q;
            A8 *a8;
            u8 *S;
            SaveData_SetByteVariable(0x16, (u8)t1);
            S = G;
            a8 = (A8 *)(*(u8 **)(S + 0x13c)) + t1;
            q = a8->first;
            for (;;) {
                b18 = (B18 *)(*(u8 **)(S + 0x140));
                if (curOther + 1 == b18[q].link || q == a8->last) break;
                q++;
            }
            SaveData_SetByteVariable(0x15, (u8)q);
        }
        func_020ef480();
        func_ov003_02139e78(ctx, 0xb, 0);
        WorldMap_BuildAreaJumpList();
        if (done != 0) goto end;
        WorldMap_UpdateAuctionState(ctx);
        t++;
    }
oc:
    if (t < W(0x7df0)) goto ob;
end:
    WorldMap_ResetMarkerToCurrentArea();
    return done == 0;
}
