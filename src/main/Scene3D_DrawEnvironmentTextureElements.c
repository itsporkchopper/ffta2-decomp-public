#include "types.h"

typedef struct { s32 f0 : 1; s32 f1 : 1; s32 f2 : 1; s32 f3 : 1; } Fl;
typedef struct { u8 id; u8 p1; s16 h2; s16 h4, h6, h8, ha; } Ec;
typedef struct { Fl fl; s16 h4, h6, h8, ha; u8 pad[0x3c]; s16 h48, h4a; } Er;
typedef struct {
    u8 id; u8 b1; u8 b2; u8 f3 : 5; u8 m3 : 3;
    s16 h4, h6;
    s16 v[4][2];
    u16 h18, h1a;
    u16 k[4];
    s16 h24, h26;
    Er *p28;
} Ee;
typedef struct { s16 h0, h2; u16 h4; u8 b6; u8 b7; u32 f8; } R;
typedef struct { u8 c0, c1, c2; } Cr;
typedef struct { u16 h0, h2; } Sp;
typedef struct { u8 pad[6]; u8 b6; u8 p7[9]; u8 b10, b11; u8 p12[0x26]; u32 f38; } Pt;
typedef struct {
    u8 p0[0xc];
    s16 hc, he;
    u8 p10[0x2a];
    u8 f3a;
    u8 p3b[3];
    u8 f3e;
    u8 p3f;
    Fl fl;
    u8 p44[0x2c];
    Pt *p70;
    Ee *p74;
    u8 p78[4];
    Ec *p7c;
    u32 f80;
} S;
typedef struct { s16 s[8]; u16 c[4]; s32 w[8]; } Q;

extern R *Scene3D_GetEnvironmentLayer(u32);
extern Cr *Scene3D_GetEnvironmentLayerColor(u32);
extern void Map_GetViewPosition(s16 *, s16 *);
extern void Graphics_SetMapRelativeViewMatrix(s32, s32, s32, s32);
extern u32 UiTexture_GetPaletteAddress(Pt *, s32);
extern Sp *UiTexture_GetRect(Pt *, u32);
extern s32 Map_HasActiveRectangleCutouts(void);
extern void *Map_GetActiveRectangleCutouts(void);
extern s32 Map_GetRectangleCutoutCount(void);
extern u32 Color_ModulateBgr555WithRgba(Cr *, u32);
extern Q *Graphics_SubtractRectsFromTexturedColorQuad(Q *, void *, s32, Q *);

#define W(a, v) (*(vu32 *)(a) = (v))

static inline void G3_TexImageParam(u32 fmt, u32 gen, u32 s, u32 t, u32 rep, u32 flip, u32 pl0, u32 addr)
{ W(0x40004a8, (addr >> 3) | (fmt << 26) | (gen << 30) | (s << 20) | (t << 23) | (rep << 16) | (flip << 18) | (pl0 << 29)); }
static inline void G3_Translate(s32 x, s32 y, s32 z) { W(0x4000470, x); W(0x4000470, y); W(0x4000470, z); }
static inline void G3_Scale(s32 x, s32 y, s32 z) { W(0x400046c, x); W(0x400046c, y); W(0x400046c, z); }
#pragma opt_loop_invariants off
#pragma opt_common_subs off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
void Scene3D_DrawEnvironmentTextureElements(S *s)
{
    u32 col;
    Q *o;
    u32 z;
    u32 one;
    u32 kk;
    signed long j;
    vu32 *b;
    s32 alpha;
    s32 xs[4];
    s32 ys[4];
    Q out[20];
    R *r9;
    Cr *r11;
    s32 i;
    Q q;
    s32 flag;
    Sp *sp;
    Q *oe;
    s32 idx;
    Ec *ec;
    s16 sc, sc2;
    s32 k;
    s32 ox, oy;
    Ee *e;
    s16 sx, sy;

    if (s->f80 == 0 || s->p70 == 0) {
        return;
    }
    r9 = Scene3D_GetEnvironmentLayer(1);
    if (r9 == 0) {
        return;
    }
    if (r9->b6 <= 1) {
        return;
    }
    Map_GetViewPosition(&sx, &sy);
    Graphics_SetMapRelativeViewMatrix(r9->h0, r9->h2, r9->h4, 0);
    W(0x4000440, 3);
    W(0x4000454, 0);
    W(0x4000440, 2);
    W(0x4000444, 0);
    W(0x400046c, 0x1000);
    W(0x400046c, 0x1000);
    W(0x400046c, 0x40000);
    G3_TexImageParam(s->p70->b6, 1, s->p70->b10, s->p70->b11, 0, 0, 1, s->p70->f38);
    {
        u32 t = s->p70->b6;
        u32 v = UiTexture_GetPaletteAddress(s->p70, 0);
        W(0x40004ac, v >> (4 - (t == 2)));
    }
    if (s->fl.f3) {
        flag = 0x8000;
    } else {
        flag = 0;
    }
    r11 = Scene3D_GetEnvironmentLayerColor(1);
    ec = s->p7c;
    idx = 0;
    goto oc;
ob:
    k = ec->h2;
    if (k <= 1) {
        k = 0;
    }
    k = 100 - k;
    ox = (s->hc * k) / 100;
    oy = (s->he * k) / 100;
    e = s->p74;
    b = (vu32 *)0x4000480;
    one = 1;
    kk = 0x1000;
    i = 0;
    goto ic;
ib:
    if (e->b1 != ec->id) goto nx;
    sp = UiTexture_GetRect(s->p70, e->b2);
    if (sp == 0) goto nx;
    alpha = e->f3;
    if (r9->b6 != 0x1f) {
        alpha = (alpha * r9->b6) / 31;
        if (alpha <= 0) goto nx;
    }
    W(0x4000444, 0);
    b[9] = ((flag | (r9->f8 << 4 | 0xc0)) | ((e->b1 % 4 + 0x17) << 24) | (alpha << 16));
    {
        s32 x0 = sp != 0 ? sp->h0 : 0;
        s32 y0;
        x0 = x0 << 12;
        xs[0] = x0;
        xs[1] = x0;
        xs[2] = x0 + (e->h18 << 12);
        xs[3] = xs[2];
        y0 = (sp != 0 ? sp->h2 : 0) << 12;
        ys[0] = y0;
        ys[3] = y0;
        ys[1] = y0 + (e->h1a << 12);
        sc = e->h24;
        sc2 = e->h26;
        ys[2] = ys[1];
    }
    if (e->p28 != 0) {
        Er *r = e->p28;
        if (r->fl.f1) {
            sc = (sc * r->h48) >> 12;
            sc2 = (sc2 * r->h4a) >> 12;
        }
        if (r->fl.f0 != 0 && sc != 0x1000) {
            sc = (s16)(sc + r->ha);
        }
    }
    if (r9->f8 != 0) {
        col = (u16)(r11->c0 | (r11->c1 << 5) | (r11->c2 << 10));
    }
    if (Map_HasActiveRectangleCutouts() == 0) {
        j = 0;
        G3_Translate(e->h4 + ox, e->h6 + oy, ec->h2);
        G3_Scale(sc, sc2, kk);
        b[0x20] = 1;
        goto vc;
    vb:
        if (r9->f8 == 0) {
            col = Color_ModulateBgr555WithRgba(r11, e->k[j]);
        }
        b[0] = col;
        b[2] = (u32)(u16)(s16)(xs[j] >> 8) | ((u32)(u16)(s16)(ys[j] >> 8) << 16);
        b[3] = (u16)e->v[j][0] | ((u32)(u16)e->v[j][1] << 16);
        b[3] = 0;
        j++;
    vc:
        if (j < 4) goto vb;
        b[0x21] = 0;
        goto pop;
    }
    j = 0;
    G3_Translate(0, 0, ec->h2);
    goto sc_;
sb:
    q.s[j] = ox + (e->h4 + (sc * e->v[j][0]) / 4096);
    q.s[4 + j] = oy + (e->h6 + (sc2 * e->v[j][1]) / 4096);
    if (j == 0) {
        if (q.s[j] >= sx + 0x100) goto sdone;
        if (q.s[4 + j] >= sy + 0xc0) goto sdone;
    } else if (j == 2) {
        if (q.s[j] <= sx) goto sdone;
        if (q.s[4 + j] <= sy) goto sdone;
    }
    if (r9->f8 == 0) {
        col = Color_ModulateBgr555WithRgba(r11, e->k[j]);
    }
    q.c[j] = col;
    q.w[j] = xs[j];
    q.w[4 + j] = ys[j];
    j++;
sc_:
    z = 0;
    if (j < 4) goto sb;
sdone:
    if (j == 4) {
        void *rc;
        s32 cnt;
        o = out;
        rc = Map_GetActiveRectangleCutouts();
        cnt = Map_GetRectangleCutoutCount();
        oe = Graphics_SubtractRectsFromTexturedColorQuad(&q, rc, cnt, o);
        if (oe != o) {
            b[0x20] = 1;
            do {
                j = 0;
                goto ec_;
            eb_:
                b[0] = o->c[j];
                b[2] = (u32)(u16)(s16)(o->w[j] >> 8) | ((u32)(u16)(s16)(o->w[4 + j] >> 8) << 16);
                b[3] = (u16)o->s[j] | ((u32)(u16)o->s[4 + j] << 16);
                b[3] = z;
                j++;
            ec_:
                if (j < 4) goto eb_;
                o++;
            } while (o != oe);
            b[0x21] = 0;
        }
    }
pop:
    W(0x4000448, one);
nx:
    i++;
    e++;
ic:
    if (i < s->f3a) goto ib;
    idx++;
    ec++;
oc:
    if (idx < s->f3e) goto ob;
    W(0x4000448, 1);
}
