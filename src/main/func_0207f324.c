#include "types.h"

typedef struct { u32 f0, f4, f8; void (*fc)(u32); } Vt;
typedef struct { u8 pad[0xc90c]; Vt *vt; } Ctx;
typedef struct { u8 pad[0x10]; u8 b10, b11; u16 p12 : 3; u16 v12 : 5; u16 r12 : 8; u8 pad14[0xc]; u32 f20; u8 pad24[8]; u16 h2c; u16 h2e; u8 pad30[4]; u8 b34, b35; u16 h36; u32 f38; } W;
typedef struct {
    u8 pad0[3]; u8 b3; u16 h4; u8 b6, b7, b8, b9, ba, bb; u8 pad_c[10];
    u8 p16_0 : 1; u8 p16_1 : 1; u8 p16_2 : 1; u8 p16_3 : 1; u8 p16_4 : 1; u8 p16_5 : 1; u8 p16_6 : 1; u8 p16_7 : 1;
} R4;
typedef struct { u8 pad[2]; u16 h2; } R68;
typedef struct { u32 f0; u16 h4; u16 h6; u32 f8; u32 fc; } A;
typedef struct { u8 pad[8]; u32 f8; } Tk;
typedef struct {
    u32 f0, f4, f8, fc, f10, f14;
    u8 pad[3];
    u8 p1b_0 : 1; u8 p1b_1 : 1; u8 p1b_2 : 1; u8 p1b_3 : 1; u8 p1b_4 : 1; u8 p1b_5 : 1; u8 p1b_6 : 1; u8 p1b_7 : 1;
} Nd;
typedef struct {
    u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 b6 : 1; u32 b7 : 1;
} F28;
typedef struct {
    u32 f0, f4;
    A *a; W *w; u32 f10; Ctx *ctx; u32 f18; u32 f1c;
    u16 h20; u8 b22; u8 p23; s16 h24; u8 p26[2];
    F28 f28; u8 pad2c[0];
} Q;
typedef struct { Q *q; u8 *buf; s32 tcnt; u32 f_c; } T;
typedef struct {
    u16 b0 : 1; u16 b1 : 1; u16 b2 : 1; u16 b3 : 1; u16 b4 : 1; u16 b5 : 1; u16 b6 : 1; u16 b7 : 1;
    u16 b8 : 1; u16 b9 : 1; u16 b10 : 1; u16 b11 : 1; u16 b12 : 1;
} YF;
typedef struct {
    W *f0; Tk *f4; Vt *f8; W *fc; u8 b10; u8 p11[3]; u8 pad14[0xe];
    u8 b12; u8 pad[0];
} Ydummy;
typedef struct {
    u32 f0, f4; u32 vt; W *w2; u8 b10; u8 p11; u8 b12; u8 p13[0x101];
    u32 f114; u8 p118[2]; YF f11a; u32 f11c; u8 p120[0xfc]; u32 f21c; Q *f220; u32 f224;
} Y;
typedef struct { u8 b0; u8 p[3]; u8 *buf; s32 ecnt; u32 f0; void *fnA; Q *qa; void *fnB; Q *qb; u8 b10, b11; u8 p2[2]; u32 fl70; u32 mask; u8 pad[4]; } E;
typedef struct {
    u32 s08, s0c, s10, s14, s18, s1c, s20, fM, fK, fJ, fI, fL, fA, fH, fG, fF, fE, fD, fC, fB, cnt, s5c, s60, s64;
    R68 *rec68;
    u8 pr[4]; u32 fl70;
    E e3, e2, e1;
    u8 buf104[0x20];
    u8 buf124[0x14];
    T t;
    Q q;
    Y y;
} L;

extern u32 func_020cb190(u32 a);
extern void func_020d6c9c(u32 a);
extern void func_02009594(void *p, s32 v, s32 n);
extern u32 func_0207c0b4(W *w);
extern void func_0207d2a4(Q *q, W *w);
extern void func_02041584(u32 a);
extern void func_020d3a2c(u32 a);
extern void *func_0201db30(u32 a, void *f, u32 b, u32 c);
extern void func_0201dcf4(Vt *v);
extern R4 *func_020cb14c(u32 a);
extern s32 func_02065ee0(u32 a);
extern void func_020250a8(u32 *out, u32 a);
extern u32 func_020b4e18(u32 a, u32 b);
extern Nd *func_0207b998(W *w);
extern Nd *func_0207b9a0(W *w, Nd *n);
extern void func_0207db8c(Q *q, u32 b, u32 c, u32 d);
extern s32 func_020672ec_dummy;
extern u8 *func_020672ec(void);
extern s32 func_020643cc(u8 *a, u32 b);
extern u32 func_0205d828(u8 *a, u32 b);
extern void func_0205e754(u32 a, u32 b, u32 c, u32 d);
extern void func_0206e6ac(u32 a, u32 b, u32 c, u32 d, u32 e);
extern s32 func_02048b88(u32 a);
extern s32 func_02048b24(u32 a);
extern s32 func_02048b6c(u32 a);
extern s32 func_02048a3c(u32 a);
extern s32 func_02048c64(u32 a, u32 b);
extern void func_020a2b0c(u32 a);
extern void func_02059264(u32 a, u32 b);
extern u32 func_0207f220(W *w);
extern void func_0202443c(E *e);
extern u32 func_0205913c(u8 *buf, u32 a);
extern s32 func_0207c654(u8 *buf, u32 r6, u32 n);
extern Nd *func_0207c150(u32 a, u32 *b);
extern u32 func_020cb3bc(u32 a);
extern u32 func_0207c314(u32 a);
extern void func_02024750(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);
extern s32 func_0207d880(W *w);
extern s32 func_0207c340(u32 *a);
extern s32 func_0206ec5c(u32 a);
extern void func_0206e018(u32 a, u8 *b, u8 *c);
extern s32 func_02065d80(u32 a);
extern void func_020662ac(u8 *s, u32 a, u32 b, u32 c, u32 d);
extern s32 func_020591ec(u32 a);
extern s32 func_020591cc(u32 a);
extern void func_02062d84(u32 a, u32 b, u32 c, u32 d);
extern void func_02049674(u32 a, Vt *b);
extern s32 func_020643e8(u8 *a);
extern s32 func_02027cec(u32 a, u32 b);
extern void func_02027e44(u32 a);
extern void func_02059b28(u8 *a);
extern void func_0207d230(Q *q);
extern s32 func_0207d178(Q *q);
extern void func_0207d144(Q *q);
extern void func_0207ec14(void);
extern void func_0207f1e0(void);
extern void func_0207e270(void);
extern void func_0207ea24(void);
extern void func_0207f270(void);
extern struct { u8 b0, b1; u8 b2 : 1; } data_02128340;

#define fA (l.fA)
#define fB (l.fB)
#define fC (l.fC)
#define fD (l.fD)
#define fE (l.fE)
#define fF (l.fF)
#define fG (l.fG)
#define fH (l.fH)
#define fI (l.fI)
#define fJ (l.fJ)
#define fK (l.fK)
#define fL (l.fL)
#define fM (l.fM)
#define cnt (l.cnt)
#define rec68 (l.rec68)
#define sp0c (l.s0c)
#define sp10 (l.s10)
#define sp14 (l.s14)
#define sp18 (l.s18)
#define sp1c (l.s1c)
#define sp20 (l.s20)
#define sp08 (l.s08)
#define sp5c (l.s5c)
#define sp60 (l.s60)
#define sp64 (l.s64)
static inline s32 ltff(A *a) { return ((volatile A *)a)->h4 < 0xff; }
#define YIELD(n) (ctx->vt->fc(n))
#define OTHER ((u8 *)ctx + 0x1b8 + 0x9c00)
#define WAITLOOP(x, LB, LC) goto LC; LB: YIELD(1); LC: if (func_020643cc(func_020672ec() + 0x1b8 + 0x9c00, (x)) == 0) goto LB

#define UNPACK(yy) \
    fA = (u8)(yy).f11a.b7; fB = (u8)(yy).f11a.b0; fC = (u8)(yy).f11a.b1; fD = (u8)(yy).f11a.b2; \
    fE = (u8)(yy).f11a.b3; fF = (u8)(yy).f11a.b4; fG = (u8)(yy).f11a.b5; fH = (u8)(yy).f11a.b6; \
    fI = (u8)(yy).f11a.b9; fJ = (u8)(yy).f11a.b10; fK = (u8)(yy).f11a.b11; fL = (u8)(yy).f11a.b8

#define BLOCKX(N) \
    if (w->f38 != 0 && ltff(a)) { \
        if (w->b35 == 1) { \
            func_0205e754(r5, a->h4, 1, 1); \
            func_0205e754(r5, a->h4, 2, 0); \
        } \
        if (w->b35 != 7 && w->b35 != 8) { \
            if (w->v12 == 0 || w->v12 > 4) { \
                WAITLOOP(w->f38, wa##N, wb##N); \
                fl = 0; \
                if (l.q.f28.b1 && l.q.h20 != 0) fl = 0x40; \
                fl |= 2; \
                func_0206e6ac(w->f38, a->h4, w->b34, (u8)fl, 0); \
                if (w->v12 == 0 && l.q.f28.b1 && func_02048b88(l.q.h20) != 0 && rec68->h2 != 0xfffb) func_020a2b0c(0x4c); \
                WAITLOOP(w->f38, wc##N, wd##N); \
                func_02059264(r5, 0); \
            } \
            l.y.b12 |= 0x40; \
        } \
    }

#define EBLOCK(ee) \
    func_02009594(&(ee), 0, 0x30); \
    (ee).b0 = sp5c; \
    (ee).ecnt = cnt; \
    (ee).buf = l.buf124; \
    (ee).fnA = func_0207db8c; \
    (ee).fnB = func_0207db8c; \
    (ee).qa = &l.q; \
    (ee).qb = &l.q; \
    (ee).f0 = a->f0; \
    (ee).b10 = w->b10; \
    (ee).b11 = w->b11; \
    (ee).fl70 = l.fl70; \
    (ee).mask = func_0207f220(w); \
    func_0202443c(&(ee)); \
    l.y.b12 |= 0x10

#define RUNFC(bb) \
    if (r5) func_02059264(r5, 1); \
    YIELD(bb); \
    if (r5) func_02059264(r5, 0)

void func_0207f324(Ctx *ctx, W *w, A *a)
{
    L l;
    u32 fl;
    R4 *r4;
    Nd *n, *r11;
    u32 r5, r6, r10;
    Nd *rr;

    l.q.f18 = a->f0;
    rec68 = (R68 *)func_020cb190(w->f20 & 0xffff);
    func_020d6c9c(0x1000);
    func_02009594(&l.q, 0, 0x2c);
    func_02009594(&l.y, 0, 0x228);
    func_02009594(&l.t, 0, 0x10);
    ((u32 *)&l.y)[2] = *(u32 *)((u8 *)ctx + 0xc90c);
    l.y.f224 = 0;
    l.y.f220 = &l.q;
    l.q.h20 = w->h2e;
    l.q.b22 = 0;
    l.t.q = &l.q;
    l.q.a = a;
    l.q.w = w;
    l.q.ctx = ctx;
    sp64 = func_0207c0b4(w);
    if (w->h2c & 0x10) sp64 = w->h36;
    func_0207d2a4(&l.q, w);
    if (w->h2c & 0x20) {
        func_02041584(1);
        func_020d3a2c(1);
    }
    if (a->f8 != 0) {
        Tk *tk;
        l.y.f11c = (u32)&a->fc;
        l.y.f114 = a->f0;
        l.y.b10 = 0;
        l.y.f224 = 1;
        l.y.w2 = w;
        l.y.f21c = (u32)a;
        l.y.f0 = (u32)w;
        *(void **)((u8 *)a->f8 + 0x21c) = (void *)func_0207ec14;
        tk = func_0201db30(5, func_0207f1e0, 0x1400, 0xa9);
        tk->f8 = (u32)&l.y;
        l.y.f4 = (u32)tk;
        func_0201dcf4((Vt *)l.y.vt);
        ((Vt *)l.y.vt)->fc(1);
    }
    l.t.buf = l.buf124;
    l.fl70 = 0;
    r4 = func_020cb14c(sp64);
    if (r4->p16_3) l.fl70 |= 1;
    if (func_02065ee0(w->f38) != 0) func_020250a8(&l.fl70, 2);
    else func_020250a8(&l.fl70, w->b34);
    if (r4->p16_6) l.fl70 |= 8;
    sp60 = sp5c = 0;
    if (w->f38 != 0) {
        sp60 = sp5c = (u8)func_020b4e18(w->f38, 2);
    }
    cnt = 0;
    n = func_0207b998(w);
    goto c1;
    b1:
    if (n->f10 != 0) {
        l.buf124[cnt] = func_020b4e18(n->f10, 2);
        if (sp5c == 0) sp5c = l.buf124[cnt];
        cnt++;
    }
    n = func_0207b9a0(w, n);
    c1:
    if (n != 0) goto b1;
    l.t.tcnt = cnt;
    if (cnt != 0) func_0207db8c(&l.q, l.buf124[0], 0, 0);
    l.q.f28.b1 = 0;
    if (r4->h4 == 0xffff || r4->h4 == 0xfffd) l.q.f28.b1 = 1;
    if (a->f0 != 0) {
        r10 = 0;
        goto c2;
        b2:
        func_0207db8c(&l.q, l.buf124[r10], 0, 0);
        r10++;
        c2:
        if ((s32)r10 < (s32)cnt && (s32)r10 < 5) goto b2;
    }
    sp14 = 0;
    UNPACK(l.y);
    fM = sp14;
    sp18 = a->h4 < 0xff;
    sp1c = 0;
    sp20 = 0;
    l.q.f28.b7 = 1;
    if (cnt != 0) {
        func_0207db8c(&l.q, l.buf124[0], sp1c, sp1c);
        r11 = func_0207b998(w);
        if (r11 != 0 && r11->f14 != 0) {
            WAITLOOP(r11->f10, wl1, wl2);
        }
    }
    if (w->f38 == 0) r5 = 0;
    else r5 = func_0205d828(OTHER, w->f38);
    switch (a->h4 < 0xff) {
    default:
        if (r4->b6 == 0xfe && r4->b7 != 0) break;
        BLOCKX(1)
        break;
    case 0:
        break;
    }
    if (r4->b3 != 0xff && a->h4 < 0xff) {
        if (fC == 0 && r4->b6 == 0xfe && r4->b7 != 0) {
            fC = 1;
            YIELD(1);
            BLOCKX(2)
        }
    } else {
        fB = 1;
        if (a->f0 != 0) {
            EBLOCK(l.e1);
        }
        if (fC == 0 && r4->b6 == 0xfe && r4->b7 != 0) {
            fC = 1;
            YIELD(1);
            BLOCKX(3)
        }
        if (fC == 0 && r4->b6 == 0xff && r4->b7 != 0) {
            fC = 1;
            if (r5) func_02059264(r5, fC);
            YIELD(r4->b7);
            if (r5) func_02059264(r5, 0);
        }
    }
    if (w->f38 == 0) goto done;
    r5 = func_0205d828(OTHER, w->f38);
    r11 = func_0207b998(w);
    top:
    r10 = 0;
    sp10 = 0;
    if (l.y.f11a.b12) {
        UNPACK(l.y);
        l.y.f11a.b12 = 0;
    }
    if (l.q.f28.b4) {
        fA = fB = 1;
        fC = fA; fD = fA; fE = fA; fF = fA; fG = fA; fH = fA; fI = fA; fJ = fA; fK = fA; fL = fA; fM = fA;
    }
    YIELD(1);
    if (r5 == 0) r6 = 0;
    else r6 = func_0205913c(l.buf104, r5);
    if (fA == 0 && func_0207c654(l.buf104, r6, 0) != 0) { r10 = 1; fA = 1; }
    if (fL == 0 && func_0207c654(l.buf104, r6, 2) != 0) { r10 = 1; fL = 1; }
    if (r10 != 0) {
        sp0c = 0;
        rr = func_0207c150(l.q.h20, &a->fc);
        if (l.q.f28.b1) {
            if (func_02048b24(l.q.h20) != 0) {
                func_020a2b0c(0x4b);
                sp0c = 1;
            } else if (func_02048b88(l.q.h20) != 0) {
                if (w->v12 == 0) func_020a2b0c(*(u8 *)(func_020cb3bc(l.q.h20) + 0xd));
                sp0c = 1;
            }
        }
        if (rr != 0 && sp0c == 0) {
            if (l.q.f28.b1 && func_02048b6c(l.q.h20) != 0) {
                if (rec68->h2 != 0xfffb) func_020a2b0c(0x4c);
            } else if (rr != 0) {
                if (func_02048a3c(l.q.h20) == 0 && !r4->p16_5) {
                    sp08 = 0;
                    if (w->b35 == 1 || r4->h4 == 0xfffd) {
                        if (*(u16 *)func_020cb3bc(l.q.h20) != 6 && fL == 0) sp08 = 1;
                    }
                    func_02024750(rr->f0, func_0207c314((u8)a->h6), sp60, 0, 0, sp08);
                }
                if (func_02048c64(l.q.h20, sp64) != 0 && rr != 0 && w->v12 == 0) func_020a2b0c(*(u16 *)((u8 *)rr + 8));
            }
        }
        if (r11 == 0 || !r11->p1b_4) func_02048c64(l.q.h20, sp64);
        fA = 1;
    }
    if (fB == 0 && func_0207c654(l.buf104, r6, r4->b3) != 0) {
        fB = 1;
        if (a->f0 != 0) {
            EBLOCK(l.e2);
        }
        if (fC == 0 && r4->b6 == 0xfe && r4->b7 != 0) {
            fC = 1;
            YIELD(1);
            BLOCKX(4)
        }
        if (fC == 0 && r4->b6 == 0xff && r4->b7 != 0) {
            if (r5) func_02059264(r5, 1);
            YIELD(r4->b7);
            if (r5) func_02059264(r5, 0);
        }
    }
    if (fM == 0 && func_0207c654(l.buf104, r6, 0xf) != 0) {
        func_020a2b0c(0x17);
        fM = 1;
    }
    if (sp20 == 0 && func_0207c654(l.buf104, r6, 0x16) != 0) {
        sp20 = 1;
        func_020a2b0c(0x5a);
    }
    if (func_0207c654(l.buf104, r6, 0x15) != 0) {
        switch (sp1c) {
        case 0: func_020a2b0c(0x30); break;
        case 1: func_020a2b0c(0x31); break;
        case 2: func_020a2b0c(0x32); break;
        }
        sp1c = (u8)(sp1c + 1);
    }
    if (fC == 0 && func_0207c654(l.buf104, r6, r4->b6) != 0) {
        fC = 1;
        if (r4->b7 != 0) {
            if (r5) func_02059264(r5, fC);
            YIELD(r4->b7);
            if (r5) func_02059264(r5, 0);
        }
    }
    if (fD == 0 && func_0207c654(l.buf104, r6, r4->b8) != 0) {
        fD = 1;
        if (r4->b9 != 0) {
            if (r5) func_02059264(r5, fD);
            YIELD(r4->b9);
            if (r5) func_02059264(r5, 0);
        }
    }
    if (fE == 0 && func_0207c654(l.buf104, r6, r4->ba) != 0) {
        fE = 1;
        if (r4->bb != 0) {
            if (r5) func_02059264(r5, fE);
            YIELD(r4->bb);
            if (r5) func_02059264(r5, 0);
        }
    }
    if (fK == 0 && func_0207c654(l.buf104, r6, 0x10) != 0) {
        fK = 1;
        func_020a2b0c(0x57);
    }
    if (fI == 0 && func_0207c654(l.buf104, r6, 0xe) != 0) {
        fI = 1;
        if (func_0206ec5c(w->f38) != 0) {
            func_0206e018(w->f38, &l.pr[3], &l.pr[2]);
            func_020662ac((u8 *)ctx + 0x3e0 + 0xc000, l.pr[3], l.pr[2], func_02065d80(w->f38) != 0, 1);
        }
    }
    if (fJ == 0 && func_0207c654(l.buf104, r6, 0xd) != 0) {
        fJ = 1;
        if (func_0206ec5c(w->f38) != 0) {
            func_0206e018(w->f38, &l.pr[1], &l.pr[0]);
            func_020662ac((u8 *)ctx + 0x3e0 + 0xc000, l.pr[1], l.pr[0], func_02065d80(w->f38) != 0, 0);
        }
    }
    if (fF == 0 && func_0207c654(l.buf104, r6, 9) != 0) {
        l.q.b22 = 0;
        sp10 = 1;
        fF = 1;
    }
    if (fG == 0 && func_0207c654(l.buf104, r6, 3) != 0) {
        if (func_0207d880(w) != 0) l.q.b22 = 1;
        sp10 = 1;
        fG = 1;
    }
    if (sp10 != 0) {
        if (l.q.f28.b1) {
            if (func_02048b24(l.q.h20) != 0 || func_02048b6c(l.q.h20) != 0) func_020a2b0c(*(u8 *)(func_020cb3bc(l.q.h20) + 0xd));
        }
        if (r11 != 0 && r11->p1b_4) {
            Tk *tk;
            l.q.f10 = (u32)r11 + 0x1c;
            l.q.f28.b2 = 1;
            l.q.f28.b0 = 0;
            l.q.f28.b0 = 1;
            tk = func_0201db30(5, func_0207e270, 0x1000, 0xa9);
            sp14 = (u32)tk;
            tk->f8 = (u32)&l.q;
        } else if (func_02048c64(l.q.h20, sp64) != 0) {
            Tk *tk;
            l.q.f10 = (u32)r11 + 0x1c;
            l.q.f28.b2 = 1;
            tk = func_0201db30(5, func_0207ea24, 0x1000, 0xa9);
            sp14 = (u32)tk;
            tk->f8 = (u32)&l.q;
        } else if (a->f0 == 0) {
            Tk *tk = func_0201db30(5, func_0207f270, 0x1000, 0xa9);
            l.t.f_c = (u32)tk;
            tk->f8 = (u32)&l.t;
        }
    }
    if (fH == 0 && func_0207c654(l.buf104, r6, 1) != 0) {
        fH = 1;
        if (r5 != 0) {
            func_02059264(r5, fH);
            while (func_0207c340(&a->fc) == 0 || l.q.f28.b2) YIELD(1);
            func_02059264(r5, 0);
            if (w->b35 == 1) {
                func_02062d84(r5, a->h4, l.q.h20, *(u16 *)((u8 *)r11 + 0x9e));
                l.q.h20 = *(u16 *)((u8 *)r11 + 0x9e);
            }
            if (func_0207d880(w) != 0) l.q.b22 = 1;
        }
    }
    if (func_020643cc(func_020672ec() + 0x1b8 + 0x9c00, w->f38) == 0) goto top;
    if (func_020591ec(r5) == 0 && func_020591cc(r5) == 0) goto top;
    if (l.q.f28.b5) {
        if (func_020591ec(r5) == 0) goto top;
        l.q.f28.b6 = 1;
        goto top;
    }
    if (sp18 != 0 && !(l.y.b12 & 0x40)) goto top;
    if (fB == 0) {
        EBLOCK(l.e3);
    }
done:
    func_02049674(a->f0, ctx->vt);
    while (func_020643e8(OTHER) == 0) YIELD(1);
    l.y.b12 |= 0x20;
    if (sp14 != 0) {
        while (l.q.f28.b2) YIELD(1);
    }
    func_020d6c9c(0x1000);
    if (l.q.f1c != 0) {
        while (func_02027cec(l.q.f1c, 4) != 0) YIELD(1);
        func_02027e44(l.q.f1c);
        l.q.f1c = 0;
    }
    do { YIELD(1); } while (l.y.f224 != 0);
    while (l.t.f_c != 0) YIELD(1);
    do { YIELD(1); } while (func_0207c340(&a->fc) == 0);
    func_020d3a2c(0);
    func_02041584(0);
    do { YIELD(1); } while (data_02128340.b2);
    func_02059b28(OTHER);
    {
        s32 v;
        do {
            YIELD(1);
            if (func_020672ec() == 0) v = 1;
            else v = func_020643e8(func_020672ec() + 0x1b8 + 0x9c00);
        } while (v == 0);
    }
    func_0207d230(&l.q);
    while (func_0207d178(&l.q) == 0) YIELD(1);
    func_0207d144(&l.q);
}
