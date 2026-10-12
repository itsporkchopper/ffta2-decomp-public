#include "types.h"
typedef struct { s16 a; s16 b; s16 c; s16 d; } Ed;
typedef struct { s16 x; s16 y; } Pt;
typedef struct { u8 pad0; u8 first; u8 last; u8 pad3[5]; } A8;
typedef struct { u8 pad[3]; u8 link; u8 pad2[20]; } B18;
typedef struct { void *p0; void *p1; void *p2; void (*fn)(s32); } Ctx;
extern u8 *data_ov003_0213f0a0;
extern s8 data_ov003_0213ee2c[];
extern s32 func_020d0c50(s32 x);
extern void func_020d0c78(s32 a, s32 b);
extern void func_ov003_02139e78(Ctx *c, s32 a, s32 b);
extern void func_ov003_021399a4(s16 *a, s16 *b, s16 *c, s32 n);
extern float func_ov003_02139b78(float u, s32 n, s16 *arr);
extern s32 func_ov003_02139c14(float x, float y, float px, float py);
extern float func_020197cc(float x);
extern s32 func_0201ead8(void);
extern u32 func_020ca450(void);
extern void func_ov003_02132fc0(s32 x);
extern void func_020ef480(void);
extern void func_ov003_0213e018(void);
extern void func_ov003_0213b58c(Ctx *c);
extern void func_ov003_02137208(void);

#define G data_ov003_0213f0a0
#define W(o) (*(s32 *)(G + (o)))

#pragma opt_strength_reduction off
BOOL func_ov003_0213b858(Ctx *ctx) {
    u8 *S;
    u32 *tbl;
    s32 idx;
    s32 done = 0;
    s32 t = 0;
    u8 *base1;
    Pt *pts;
    s32 cur;
    s32 curOther = 0;
    float last = 0;
    s32 k;
    s32 r1;
    Ed *e;
    idx = data_ov003_0213ee2c[func_020d0c50(0x16)];
    tbl = *(u32 **)(G + 0xd8);
    base1 = (u8 *)(tbl + 2) + tbl[0] * 4;
    pts = (Pt *)(base1 + tbl[1] * 8);
    cur = idx;
    goto oc;
ob:
    {
        float px, py, acc, pcx, pcy;
        s32 m, lim, n;
        func_ov003_02139e78(ctx, 10, 0);
        k = 0;
        e = (Ed *)base1 + G[0x7df8 + t];
        W(0x835c) = 0;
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
        func_ov003_021399a4((s16 *)(G + 0x7e38), (s16 *)(G + 0x7eb8), (s16 *)(G + 0x7f3c), W(0x835c));
        func_ov003_021399a4((s16 *)(G + 0x7e78), (s16 *)(G + 0x7eb8), (s16 *)(G + 0x814c), W(0x835c));
        acc = 0;
        n = W(0x835c);
        px = 4096.0f * (float)*(s16 *)(G + 0x7e38);
        py = 4096.0f * (float)*(s16 *)(G + 0x7e78);
        pcx = px;
        pcy = py;
        lim = 0xf0 * (n - 1);
        for (m = 1; m < lim; m++) {
            float u = (float)m / 240.0f;
            float x = 4096.0f * func_ov003_02139b78(u, W(0x835c), (s16 *)(G + 0x7f3c));
            float y = 4096.0f * func_ov003_02139b78(u, W(0x835c), (s16 *)(G + 0x814c));
            float dx = x - px;
            float dy = y - py;
            float dist = func_020197cc(dx * dx + dy * dy);
            acc = acc + dist;
            px = x;
            py = y;
            if (!(acc - last < 4096.0f)) {
                s32 r;
                W(0x2d8) = func_ov003_02139c14(x, y, pcx, pcy);
                last = acc;
                pcx = x;
                *(s32 *)(*(u8 **)(G + 0x1c0) + 4) = (s32)x;
                pcy = y;
                *(s32 *)(*(u8 **)(G + 0x1c0) + 8) = (s32)y;
                r = func_0201ead8();
                if (func_020ca450() & 2) r = 2;
                if (r & 2) {
                    func_ov003_02132fc0(4);
                    done = 1;
                }
                ctx->fn(1);
            }
        }
        {
            s32 t1 = cur + 1;
            A8 *a8;
            B18 *b18;
            s32 q;
            s32 want;
            func_020d0c78(0x16, (u8)t1);
            S = G;
            a8 = (A8 *)(*(u8 **)(S + 0x13c)) + t1;
            want = curOther + 1;
            q = a8->first;
            for (;;) {
                b18 = (B18 *)(*(u8 **)(S + 0x140));
                if (want == b18[q].link || q == a8->last) break;
                q++;
            }
            func_020d0c78(0x15, (u8)q);
        }
        func_020ef480();
        func_ov003_02139e78(ctx, 0xb, 0);
        func_ov003_0213e018();
        if (done != 0) goto end;
        func_ov003_0213b58c(ctx);
        t++;
    }
oc:
    if (t < W(0x7df0)) goto ob;
end:
    func_ov003_02137208();
    return done == 0;
}
#pragma opt_strength_reduction reset
