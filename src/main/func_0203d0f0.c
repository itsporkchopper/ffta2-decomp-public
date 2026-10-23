#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_loop_invariants off
typedef struct { u8 b0; u8 pad[6]; u8 b7; u8 pad2[8]; } E16;
typedef struct { s16 n; s16 pad; E16 e[1]; } A;
typedef struct { u16 h0; u16 h2; u32 w4; } E8;
typedef struct { u8 pad[0x10]; E8 *tab; } P8;
typedef struct N {
    struct N *next; u8 pad[4]; s32 f8; u32 fc; void *f10; void *f14; struct N *f18;
    u16 f1c; u8 b1e; u8 b1f; u32 f20; u32 f24;
} N;
typedef struct T {
    struct T *next; u8 pad[4]; s32 f8; u32 fc; void *f10; void *f14; N *f18;
    u16 arr[0x20]; s16 n; u8 b5e; u8 b5f; N *f60; void (*f64)(struct T *, void *); void *f68;
} T;
typedef struct {
    u8 pad[0x3dc0];
    N *f3dc0; N *f3dc4; N *f3dc8; N *f3dcc; T *f3dd0; u32 f3dd4; u32 (*f3dd8)(u32);
    void *(*f3ddc)(u32); void *(*f3de0)(u32); u32 f3de4; u32 f3de8;
} C;
static inline BOOL fl(u32 v)
{
    switch (v & 0x80000000) { default: return 1; case 0: return 0; }
}
extern u8 data_0211c0d8[];
extern u8 data_0211c0f4[];
extern s32 func_0201fa04(void);
extern u32 func_0201fce4(u32 a, void *b, u32 c, s32 d);
extern u32 func_0201fea0(u32 h);
extern void func_0201ff60(u32 a, void *b, u32 c);
extern void func_0201ff84(u32 a, void *b, u32 c, u32 d);
extern s32 func_02020000(u32 h);
extern void func_0201ffe8(u32 h);
extern void func_0201f188(void *p);
extern void *func_020415a0(void *l, void *n);
extern void *func_020415d8(void *l, void *n);
extern void *func_020415ec(void *l, void *n);
extern N *func_02041624(void *l, u32 k);
extern void func_02009594(void *p, s32 v, s32 n);
extern void func_020097d8(void *d, void *s);
extern void func_0203cac4(void *p);
extern BOOL func_0203cbb4(void *c, u32 a, u32 b, s32 j, s32 i);
extern void func_0203cc04(void *r, void *c, u32 a);
extern N *func_0203cf54(void *c);
extern N *func_0203cf90(void *c);
extern N *func_0203cfd8(void *c);
extern N *func_0203d00c(void *c);
extern s32 func_0203d054(void *c, u32 n);
extern u32 func_0203d08c(void *c, void *a, u32 b, void *out, void *outb);
void func_0203d0f0(C *c)
{
    T *t;
    T *nx;
    s32 again;
    s32 i;
    s32 j;
    E16 *e;
    u32 id;
    u32 key;
    N *r;
    N *o;
    N *n;
    E8 *e8;
    s32 k;
    u32 sz;
    void *buf;
    void *bufb;
    t = c->f3dd0;
    goto ocond;
obody:
    nx = t->next;
    again = 0;
top:
    switch (t->b5f) {
    case 0:
        if (t->f10 == 0) {
            if (func_0201fa04() <= 0) return;
            t->f14 = func_0201fce4(c->f3de8, data_0211c0d8, t->fc, 1);
            sz = func_0201fea0(t->f14);
            t->f10 = (void *)c->f3de0(sz);
            func_0201ff60(t->f14, t->f10, sz);
            break;
        }
        if (t->f14 != 0) {
            if (func_02020000(t->f14) != 0) {
                func_0201ffe8(t->f14);
                t->f14 = 0;
            }
            break;
        }
        if (t->f60 != 0) {
            c->f3dc0 = func_020415a0(c->f3dc0, t->f60);
            t->f60 = 0;
            break;
        }
        t->n--;
        if (t->n < 0) {
            func_0201f188(t->f10);
            func_0203cac4(t->f18);
            c->f3dd0 = func_020415ec(c->f3dd0, t);
            func_0201f188(t);
            return;
        }
        if (func_0201fa04() <= 0) {
            t->n++;
            return;
        }
        again = 1;
        id = t->arr[t->n];
        i = 0;
        goto c1;
b1:
        j = 0;
        goto c2;
b2:
        key = i | (((j & 3) << 4) | (id << 8));
        r = func_02041624(c->f3dc0, key | (t->fc << 16));
        if (r != 0) {
            func_0203cc04(r, c, t->fc);
            again = 0;
        }
        j++;
c2:
        if (j <= 1) goto b2;
        i++;
c1:
        if (i < 4) goto b1;
        if (again == 0) {
            again = 1;
            break;
        }
        i = 0;
        goto c3;
b3:
        j = 0;
        goto c4;
b4:
        if (func_0203cbb4(c, t->fc, id, j, i)) {
            key = i | (((j & 3) << 4) | (id << 8));
            again = func_0203d08c(c, t->f10, (u16)key, &buf, &bufb);
            if (again != 0) {
                o = func_0203cfd8(c);
                o->f10 = buf;
                o->f24 = again;
                o->fc = key | (t->fc << 16);
                o->f1c = t->fc;
                o->b1e = j;
                o->b1f = i;
                o->f8++;
                r = func_02041624(c->f3dcc, t->fc);
                if (r == 0) {
                    again = func_0203d08c(c, t->f10, 0xf0, &buf, &bufb);
                    r = func_0203d00c(c);
                    r->f10 = buf;
                    r->f14 = (void *)again;
                    r->fc = t->fc;
                    c->f3dcc = func_020415d8(c->f3dcc, r);
                }
                r->f8++;
                o->f14 = r;
                r = func_02041624(c->f3dc8, t->fc);
                if (r == 0) {
                    again = func_0203d08c(c, t->f10, 0xff, &buf, &bufb);
                    r = func_0203cf90(c);
                    r->f10 = buf;
                    r->f14 = (void *)again;
                    r->fc = t->fc;
                    c->f3dc8 = func_020415d8(c->f3dc8, r);
                }
                r->f8++;
                o->f18 = r;
                if (t->b5e & 1) {
                    A *a = (A *)((N *)o->f10);
                    k = 0;
                    e = a->e;
                    goto c5;
b5:
                    if (e->b0 == 1) {
                        r = func_02041624(c->f3dc4, e->b7 | (t->fc << 16));
                        if (r != 0) {
                            r->f8++;
                        } else {
                            n = func_02041624(t->f18, e->b7);
                            if (n == 0) {
                                n = c->f3de0(0x18);
                                func_02009594(n, 0, 0x18);
                                n->fc = e->b7;
                                t->f18 = func_020415a0(t->f18, n);
                            }
                            n->f8++;
                        }
                    }
                    k++;
                    e++;
c5:
                    if (k < ((A *)o->f10)->n) goto b5;
                    t->b5f = 1;
                }
                if (t->b5e & 1) o->f20 |= 1;
                t->f60 = func_020415d8(t->f60, o);
            }
        }
        j++;
c4:
        if (j <= 1) goto b4;
        i++;
c3:
        if (i < 4) goto b3;
        return;
    case 1:
    case 2:
        if (t->f18 != 0) {
            if (func_0201fa04() <= 0) break;
            n = t->f18;
            e8 = (E8 *)((u8 *)((P8 *)t->f60->f18)->tab + 0) + n->fc;
            if (n->f14 == 0) {
                n->f10 = (void *)c->f3de0(e8->h2);
                n->f14 = (void *)func_0201fce4(c->f3de4, data_0211c0f4, t->fc & ~0x80000000, 1);
                func_0201ff84((u32)n->f14, n->f10, e8->w4, e8->h2);
                break;
            }
            if (func_02020000((u32)n->f14) == 0) break;
            func_0201ffe8((u32)n->f14);
            n->f14 = 0;
            o = func_0203cf54(c);
            if (t->b5e & 2) o->f10 = (void *)c->f3ddc(e8->h2);
            else o->f10 = (void *)func_0203d054(c, e8->h2);
            o->f14 = (void *)(u32)e8->h2;
            func_020097d8(n->f10, o->f10);
            t->f18 = func_020415ec(t->f18, n);
            if (fl(t->fc)) o->fc = n->fc | (t->fc << 16) | 0x80000000;
            else o->fc = n->fc | (t->fc << 16);
            c->f3dc4 = func_020415a0(c->f3dc4, o);
            o->f8 = n->f8;
            if (n->f10 != 0) func_0201f188(n->f10);
            func_0201f188(n);
        }
        if (t->f18 != 0) break;
        if (t->b5f != 2) {
            t->b5f = 0;
            return;
        }
        if (t->f64 != 0) t->f64(t, t->f68);
        c->f3dd0 = func_020415ec(c->f3dd0, t);
        func_0203cac4(t->f18);
        func_0201f188(t);
        return;
    default:
        break;
    }
    if (again != 0) goto top;
    t = nx;
ocond:
    if (t != 0) goto obody;
}
