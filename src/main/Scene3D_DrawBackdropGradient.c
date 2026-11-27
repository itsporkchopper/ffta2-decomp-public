#include "types.h"

typedef struct { s32 f0 : 1; s32 f1 : 1; s32 f2 : 1; s32 f3 : 1; s32 f4 : 1; } Fl;
typedef struct { s16 h0, h2; u16 h4; u8 b6; u8 b7; u32 f8; } R;
typedef struct { u8 c0, c1, c2; } Cr;
typedef struct {
    u8 p0[0x10];
    s16 h10, h12, h14, h16;
    u8 p18[0x28];
    Fl fl;
    u8 p44[4];
    u8 f48;
    u8 p49;
    u16 h4a[8];
    u8 p5a[0];
    u16 h5a[8];
    u8 p6a[0x16];
    u32 f80;
    u32 f84;
} S;
typedef struct { s16 s[8]; u16 c[4]; s32 w[8]; } Q;

extern R *Scene3D_GetEnvironmentLayer(u32);
extern Cr *Scene3D_GetEnvironmentLayerColor(u32);
extern void Map_GetViewPosition(s16 *, s16 *);
extern s32 Map_GetViewScale(void);
extern void Map_GetViewBounds(s16 *);
extern void Graphics_SetMapRelativeViewMatrix(s32, s32, s32, s32);
extern s32 _s32_div_f(s32, s32);
extern s32 Map_HasActiveRectangleCutouts(void);
extern void *Map_GetActiveRectangleCutouts(void);
extern s32 Map_GetRectangleCutoutCount(void);
extern u16 Color_ModulateBgr555WithRgba(Cr *, u32);
extern Q *Graphics_SubtractRectsFromColorQuad(Q *, void *, s32, Q *);

#define W(a, v) (*(vu32 *)(a) = (v))
#define PK(v) ((u32)(u16)((s32)((v) << 8) >> 16) << 16)

#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_common_subs off
#pragma opt_propagation off
void Scene3D_DrawBackdropGradient(S *s)
{
    s16 rc[4];
    Q *oe;
    Q out[20];
    s16 sx;
    s16 sy;
    R *r4;
    void *rc2;
    s32 alpha;
    s32 j;
    s32 sc;
    s32 wd;
    s32 i;
    s32 n;
    s32 ya;
    s32 yb;
    u32 ybl;
    Q q;
    s32 limx;
    u16 c3;
    s32 limy;
    u32 xl;
    u32 yal;
    s16 xx;
    u16 col;
    u32 xrl;
    u32 w0;
    u32 w1;
    s16 xr;
    u32 w2;
    u32 w3;
    Cr *cr;
    Q *o;

    if (s->f84 == 0) {
        return;
    }
    r4 = Scene3D_GetEnvironmentLayer(2);
    if (r4 == 0) {
        return;
    }
    if (r4->b6 <= 1) {
        return;
    }
    alpha = 0x1f;
    if (r4->b6 != 0x1f) {
        alpha = (0x1f * r4->b6) / 31;
        if (alpha <= 0) {
            return;
        }
    }
    limx = 0x100;
    limy = 0xc0;
    sc = Map_GetViewScale();
    if (sc > 0 && sc < 0x1000) {
        s32 m;
        s32 a;
        s32 b;
        Map_GetViewBounds(rc);
        a = (sc * (rc[2] - rc[0])) / 4096;
        m = 0x1000;
        if (a < 0x100) {
            m = (s32)((u32)a << 12) / 0x100;
        }
        b = (sc * (rc[3] - rc[1])) / 4096;
        a = 0x1000;
        if (b < 0xc0) {
            limx = (s32)((u32)b << 12);
            a = limx / 0xc0;
        }
        if (m < a) {
            a = (s32)((u32)sc * (u32)m);
        } else {
            a = (s32)((u32)sc * (u32)a);
        }
        sc = a / 4096;
        limx = _s32_div_f(0x101000, sc);
        limy = _s32_div_f(0xc1000, sc);
    }
    Graphics_SetMapRelativeViewMatrix(r4->h0, r4->h2, r4->h4, 0);
    W(0x4000440, 3);
    W(0x4000454, 0);
    W(0x4000440, 2);
    W(0x4000444, 0);
    W(0x40004a8, 0x20000000);
    W(0x40004a4, ((s->fl.f4 ? 0x8000 : 0) | ((r4->f8 * 16) | 0xc0)) | (alpha << 16));
    Map_GetViewPosition(&sx, &sy);
    xx = sx;
    xr = (s16)(xx + limx);
    wd = s->h16 - s->h12;
    cr = Scene3D_GetEnvironmentLayerColor(2);
    i = 0;
    goto oc;
ob:
    ya = (s32)((u32)wd * s->h4a[i]) >> 12;
    ya = s->h12 + ya;
    yb = s->h12 + ((s32)((u32)wd * s->h4a[i + 1]) >> 12);
    if (i != 0 && i != n - 2) {
        if (yb <= sy) goto nx;
        if (ya >= sy + limy) goto nx;
    }
    if (Map_HasActiveRectangleCutouts() == 0) {
        W(0x4000500, 1);
        col = Color_ModulateBgr555WithRgba(cr, s->h5a[i]);
        yal = (u32)(u16)(s16)ya << 16;
        xl = (u16)xx;
        w0 = yal | xl;
        W(0x4000480, col);
        W(0x400048c, w0);
        W(0x400048c, 0);
        col = Color_ModulateBgr555WithRgba(cr, s->h5a[i + 1]);
        W(0x4000480, col);
        ybl = (u32)(u16)(s16)yb << 16;
        w1 = ybl | xl;
        W(0x400048c, w1);
        W(0x400048c, 0);
        col = Color_ModulateBgr555WithRgba(cr, s->h5a[i + 1]);
        W(0x4000480, col);
        xrl = (u16)xr;
        w2 = ybl | xrl;
        W(0x400048c, w2);
        W(0x400048c, 0);
        col = Color_ModulateBgr555WithRgba(cr, s->h5a[i]);
        W(0x4000480, col);
        w3 = yal | xrl;
        W(0x400048c, w3);
        W(0x400048c, 0);
        if (i == 0 && ya > sy) {
            yal = (u16)sy;
            W(0x400048c, (yal << 16) | (u16)xx);
            W(0x400048c, 0);
            W(0x400048c, w0);
            W(0x400048c, 0);
            W(0x400048c, w3);
            W(0x400048c, 0);
            W(0x400048c, (yal << 16) | (u16)xr);
            W(0x400048c, 0);
        }
        if (i == s->f48 - 2 && yb < sy + limy) {
            col = Color_ModulateBgr555WithRgba(cr, s->h5a[i + 1]);
            W(0x4000480, col);
            W(0x400048c, w1);
            W(0x400048c, 0);
            ybl = (u16)(s16)(sy + limy);
            {
                u32 l = (u16)xx;
                u32 h = ybl << 16;
                W(0x400048c, l | h);
                W(0x400048c, 0);
                W(0x400048c, (u16)xr | h);
            }
            W(0x400048c, 0);
            W(0x400048c, w2);
            W(0x400048c, 0);
        }
        W(0x4000504, 0);
        goto nx;
    }
    col = Color_ModulateBgr555WithRgba(cr, s->h5a[i]);
    q.c[0] = col;
    q.s[0] = xx;
    q.s[4] = ya;
    col = Color_ModulateBgr555WithRgba(cr, s->h5a[i + 1]);
    q.c[1] = col;
    q.s[1] = xx;
    q.s[5] = yb;
    col = Color_ModulateBgr555WithRgba(cr, s->h5a[i + 1]);
    q.c[2] = col;
    q.s[2] = xr;
    q.s[6] = yb;
    col = Color_ModulateBgr555WithRgba(cr, s->h5a[i]);
    q.c[3] = col;
    q.s[3] = xr;
    q.s[7] = ya;
    c3 = col;
    o = out;
    rc2 = Map_GetActiveRectangleCutouts();
    oe = Graphics_SubtractRectsFromColorQuad(&q, rc2, Map_GetRectangleCutoutCount(), out);
    W(0x4000500, 1);
    if (oe != out) {
        do {
            j = 0;
            goto emit_check1;
    emit_body1:
                W(0x4000480, o->c[j]);
                W(0x400048c, (u16)o->s[j] | ((u32)(u16)o->s[4 + j] << 16));
                W(0x400048c, 0);
                j++;
    emit_check1:
            if (j < 4) goto emit_body1;
            o++;
        } while (o != oe);
    }
    if (i == 0 && ya > sy) {
        q.c[0] = c3;
        q.s[0] = xx;
        q.s[4] = sy;
        q.c[1] = c3;
        q.s[1] = xx;
        q.s[5] = ya;
        q.c[2] = c3;
        q.s[2] = xr;
        q.s[6] = ya;
        q.c[3] = c3;
        q.s[3] = xr;
        q.s[7] = sy;
        o = out;
        rc2 = Map_GetActiveRectangleCutouts();
        oe = Graphics_SubtractRectsFromColorQuad(&q, rc2, Map_GetRectangleCutoutCount(), out);
        if (oe != out) {
            do {
                j = 0;
                goto emit_check2;
    emit_body2:
                    W(0x4000480, o->c[j]);
                    W(0x400048c, (u16)o->s[j] | ((u32)(u16)o->s[4 + j] << 16));
                    W(0x400048c, 0);
                    j++;
    emit_check2:
                if (j < 4) goto emit_body2;
                o++;
            } while (o != oe);
        }
    }
    if (i == s->f48 - 2 && yb < sy + limy) {
        col = Color_ModulateBgr555WithRgba(cr, s->h5a[i + 1]);
        q.c[0] = col;
        q.s[0] = xx;
        q.s[4] = yb;
        q.c[1] = col;
        q.s[1] = xx;
        q.s[5] = sy + limy;
        q.c[2] = col;
        q.s[2] = xr;
        q.s[6] = sy + limy;
        q.c[3] = col;
        q.s[3] = xr;
        q.s[7] = yb;
        o = out;
        rc2 = Map_GetActiveRectangleCutouts();
        oe = Graphics_SubtractRectsFromColorQuad(&q, rc2, Map_GetRectangleCutoutCount(), out);
        if (oe != out) {
            do {
                j = 0;
                goto emit_check3;
    emit_body3:
                    W(0x4000480, o->c[j]);
                    W(0x400048c, (u16)o->s[j] | ((u32)(u16)o->s[4 + j] << 16));
                    W(0x400048c, 0);
                    j++;
    emit_check3:
                if (j < 4) goto emit_body3;
                o++;
            } while (o != oe);
        }
    }
    W(0x4000504, 0);
nx:
    i++;
oc:
    n = s->f48;
    if (i < n - 1) goto ob;
    W(0x4000448, 1);
}
