#include "types.h"

typedef struct Nd {
    struct Nd *next;
    u8 pad4[0xc];
    s32 f10;
    s32 f14;
    u16 h18;
    u16 h1a;
    u16 h1c;
    s16 s1e;
} Nd;

typedef struct F {
    u8 pad0[8];
    Nd *head;
} F;

typedef struct R {
    u8 b0;
    u8 b1;
    u16 raw;
    u32 pad4[2];
    u32 w0c;
    u32 w10;
    u32 pad14[2];
} R;

typedef struct RB {
    u16 f0 : 1;
} RB;

typedef struct Tk {
    u8 pad0[0x2c];
    u16 h2c;
    u16 pad2e;
    u16 h30;
    u8 pad32[6];
    u32 f38;
} Tk;

typedef struct Ek {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[6];
    u8 nib : 4;
    u8 hi : 4;
    u8 pad1b[0x49];
    u16 h64;
    u8 pad66[2];
    u16 lo8 : 8;
    u16 hi8 : 8;
    u8 pad6a[4];
    s16 s6e;
} Ek;

typedef struct Pl {
    u8 pad0[0x34];
    u16 h34;
    u16 h36;
    u16 h38;
    u16 h3a;
} Pl;

typedef struct Z {
    u8 pad0[0x10];
    s16 s10;
    u8 pad12[10];
    u8 b1c;
} Z;

extern s32 func_020b5424(s32, s32);
extern s32 func_02063d78(s32, s32, s32, s32, s32, s32, u32, void *);
extern void func_02009594(void *, u32, u32);
extern void func_02063674(s32, u32);
extern void func_02063ce0(s32, s32, void *, void *, void *, void *);
extern void func_0205ea6c(s32, s32);
extern s32 func_02048bb4(void);
extern void func_020670a8(s32);
extern void func_0206706c(s32);
extern s32 func_0207a444(void *, void *, void *, s32, s32, s32, u32, s32, s32, s32, s32, s32, s32, s32);
extern u32 func_020b82c8(u32, u32);
extern u8 *func_020b4e18(s32, s32);
extern void func_020cb068(u32);
extern u8 *func_0207b898(void *);
extern Ek *func_0207b8dc(void *, s32, s32);
extern s32 func_02011d18(s32);
extern void *func_020427b8(u32);
extern u32 func_020415a0(u32, void *);
extern void func_020bd2fc(u32);
extern s32 func_020ec1ac(void *, s32);

static inline s32 fxm(s32 a, s32 b)
{
    return (s32)(((s64)a * b + 0x800) >> 12);
}

#pragma opt_propagation off
#pragma opt_common_subs off
void func_0207af50(u8 *a, u8 *b, s32 c, s32 d, s32 e, F *f)
{
    Nd *n;
    Nd *prev;
    s32 flag;
    s32 v34;
    s32 x, y;
    struct {
        u8 p74[2];
        u8 p76[2];
        u8 q78[2];
        u8 q7a[2];
        u32 o7c;
        R r;
    } L;
    s32 A = 0x1d5;
    s32 B = 0x31f;
    s32 C = -999;
    n = f->head;
    prev = 0;
    goto cond;
body:
    v34 = 0x1000;
    flag = 0;
    if (e == 0) {
        c = (u8)func_020b5424(n->f14, 0x2e);
        d = (u8)func_020b5424(n->f14, 0x2f);
    }
    x = (u8)func_020b5424(n->f10, 0x2e);
    y = (u8)func_020b5424(n->f10, 0x2f);
    if (func_02063d78(n->f14, n->f10, c, d, (s8)x, (s8)y, n->h1a, &L.o7c) == 0) goto next;
    func_02009594(&L.r, 0, 0x1c);
    if (e == 0) func_02063674(n->f10, n->h18);
    switch (n->h18 - (B + 0x17)) {
    case 9:
        v34 = 0x1800;
    case 6:
    case 7:
    case 19:
        L.r.w10 = 0;
        L.q7a[0] = x;
        L.q7a[1] = y;
        L.r.w0c = B;
        L.q78[0] = c;
        L.q78[1] = d;
        func_02063ce0(n->f10, n->f14, L.q7a, L.q78, L.p76, L.p74);
        L.r.b0 = L.p74[0];
        L.r.b1 = L.p74[1];
        func_0205ea6c(n->f10, 0);
        if (func_02048bb4() != 0) L.r.raw |= 0x1000;
        if (e == 0) {
            if (n->f14 != 0) func_020670a8(n->f14);
            func_0206706c(n->f10);
        }
        func_0207a444(a, b, &L.r, n->f10, x, y, n->h18, e, (s32)f, 1, 0, n->h18 != 0x33c, v34, 0);
        flag = 1;
        break;
    case 10: {
        s32 t;
        L.r.w0c = n->h1a;
        L.r.raw = (L.r.raw & ~1) | 1;
        L.r.w10 = n->h1c;
        L.r.b0 = c;
        L.r.b1 = d;
        if (e == 0) {
            if (n->f14 != 0) func_020670a8(n->f14);
            func_0206706c(n->f10);
        }
        if (prev == 0 || n->f10 != prev->f10) t = 1; else t = 0;
        func_0207a444(a, b, &L.r, n->f10, x, y, n->h18, e, (s32)f, 1, 1, t, 0x1000, 0);
        flag = 1;
        break;
    }
    case 11:
    case 13:
    case 21: {
        s32 h;
        L.r.raw |= 0x8000;
        h = n->h18;
        if (h == A + 0x16c) {
            L.r.w0c = 0x3d;
            L.r.w10 = (u16)func_020b82c8(0x3d, 3);
            *(u32 *)(func_020b4e18(n->f10, 1) + 0x14) |= 0x2000;
        } else if (h == B + 0x24) {
            L.r.w0c = A;
            L.r.w10 = (u16)func_020b82c8(A, 0x8f);
        } else if (h == 0x520 - A) {
            L.r.w0c = 0x154;
            L.r.w10 = (u16)func_020b82c8(0x154, 0x2b);
        }
        L.r.b0 = x;
        L.r.b1 = y;
        L.r.raw |= 2;
        func_0207a444(a, b, &L.r, n->f10, x, y, n->h18, e, (s32)f, 1, 1, 1, 0x1000, 0);
        flag = 1;
        break;
    }
    case 0:
    case 1:
    case 2:
    case 18: {
        s32 h;
        L.r.raw |= 0x100;
        L.r.w10 = n->h1c;
        h = n->h18;
        if (h <= 0x338) {
            if (h >= B + 0x17) {
                if (h == B + 0x17) L.r.w0c = 0xda;
                else if (h == B + 0x18) L.r.w0c = 0xc7;
                else if (h == 0x338) L.r.w0c = A + 0x58;
            }
        } else {
            if (h == 0x348) L.r.w0c = A - 0x40;
        }
        L.r.b0 = x;
        L.r.b1 = y;
        L.r.raw |= 2;
        L.r.raw &= ~1;
        func_0207a444(a, b, &L.r, n->f10, x, y, n->h18, e, (s32)f, 1, 1, 1, 0x1000, 0);
        flag = 1;
        break;
    }
    case 14:
    case 16:
    case 20:
    case 22: {
        Tk *t;
        Ek *k;
        L.r.raw |= 0x100;
        func_020cb068(n->h1a);
        t = (Tk *)func_0207b898(a);
        t->h30 = n->h18;
        t->h2c = 5;
        t->f38 = n->f10;
        k = func_0207b8dc(t, 0, 0);
        k->f10 = n->f10;
        k->nib = 1;
        k->h64 = 1;
        k->s6e = n->s1e;
        k->lo8 = k->lo8 + 1;
        ((u8 *)t)[0x34] = func_020b5424(n->f10, 0x30);
        switch (n->h18 - 0x344) {
        case 0: {
            if (e == 0) {
                Pl *p = (Pl *)n->f10;
                s32 v = p->h38 + n->s1e;
                if (v > p->h3a) v = p->h3a;
                p->h38 = v;
            }
            ((u8 *)k)[0x6d] = 2;
            ((u8 *)k)[0x6c] = 2;
            break;
        }
        case 2: {
            k->s6e = fxm(n->s1e << 12, A - 0x3b);
            if (k->s6e <= 0) k->s6e = 1;
            if (e == 0) {
                Pl *p = (Pl *)n->f10;
                s32 v = p->h34 + k->s6e;
                if (v > p->h36) v = p->h36;
                p->h34 = v;
            }
            ((u8 *)k)[0x6d] = 2;
            ((u8 *)k)[0x6c] = 1;
            break;
        }
        case 8: {
            s32 v;
            k->s6e = fxm(n->s1e << 12, B + 0x14);
            v = k->s6e;
            if (v < C) v = C;
            else if (v > -C) v = B + 0xc8;
            k->s6e = v;
            if (k->s6e <= 0) k->s6e = 1;
            if (e == 0) {
                Pl *p = (Pl *)n->f10;
                s32 w = p->h38 + k->s6e;
                if (w > p->h3a) w = p->h3a;
                p->h38 = w;
            }
            ((u8 *)k)[0x6d] = 2;
            ((u8 *)k)[0x6c] = 2;
            break;
        }
        case 6: {
            s32 v;
            Z *z;
            t->h2c &= ~4;
            ((u8 *)k)[0x6d] = 2;
            ((u8 *)k)[0x6c] = 0;
            k->s6e = func_02011d18(n->s1e * 10);
            v = k->s6e;
            if (v < C) v = C;
            else if (v > -C) v = B + 0xc8;
            k->s6e = v;
            z = func_020427b8(0x20);
            func_02009594(z, 0, 0x20);
            z->s10 = k->s6e;
            z->b1c = 1;
            *(u32 *)(a + 0x18) = func_020415a0(*(u32 *)(a + 0x18), z);
            func_020bd2fc((u16)z->s10);
            break;
        }
        }
        flag = 1;
        break;
    }
    default:
        break;
    }
    if (flag != 0) {
        if (func_020ec1ac(b + 0x94 + 0xc400, n->f10) != 0) {
            *(u32 *)(b + 0x930 + 0xc000) |= 8;
        }
    }
next:
    prev = n;
    n = n->next;
cond:
    if (n != 0) goto body;
}
