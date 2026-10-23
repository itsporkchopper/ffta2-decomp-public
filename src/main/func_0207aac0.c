#include "types.h"

typedef struct N {
    struct N *next;
    u8 pad4[0xc];
    s32 f10;
    u16 h14;
    u16 b0 : 1;
    u16 b1 : 1;
    u16 b2 : 1;
    u16 b3 : 1;
} N;

typedef struct E {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[4];
    u16 h18;
    u8 b1a;
    u8 b1b;
    u16 h1c;
} E;

typedef struct Z {
    u8 pad0[0x10];
    u16 h10;
    u8 pad12[10];
    u8 b1c;
} Z;

typedef struct C {
    u8 pad0[0xc];
    N *l0c;
    u32 l10;
} C;

extern u8 *func_0207b898(void *);
extern N *func_020415ec(N *, N *);
extern u32 func_020415a0(u32, void *);
extern s32 func_020b5980(s32, s32);
extern E *func_0207b8dc(void *, s32, s32);
extern void func_02062f00(s32, s32, s32);
extern u32 func_020b4e18(s32, s32);
extern u16 func_02070478(void *, s32, s32, void *, s32);
extern void func_020f1358(u32, s32);
extern void *func_020427b8(u32);
extern void func_02009594(void *, u32, u32);
extern u8 data_0211c8f4[];

static inline BOOL chk400(E *e) { return (func_020b4e18(e->f10, 8) & 0x400) != 0; }
static inline BOOL chk1(E *e) { return (func_020b4e18(e->f10, 8) & 1) != 0; }

#pragma opt_lifetimes off
#pragma opt_common_subs off
void func_0207aac0(u8 *a, u8 *b, C *c)
{
    u8 *g;
    N *n;
    N *m;
    E *e;
    u8 *t;
    if (c->l0c == 0) return;
    t = func_0207b898(b);
    t[0x35] = 2;
    n = c->l0c;
    goto c1;
b1:
    if (n->h14 == 2) {
        m = c->l0c;
        goto c2;
    b2:
        if (m != n && n->f10 == m->f10) m->h14 = 3;
        m = m->next;
    c2:
        if (m != 0) goto b2;
    }
    n = n->next;
c1:
    if (n != 0) goto b1;
    n = c->l0c;
    g = a + 0x6c;
    goto c3;
b3:
    m = n->next;
    c->l0c = func_020415ec(c->l0c, n);
    if (n->h14 == 3) goto next;
    if (n->h14 == 0 && func_020b5980(n->f10, 1) == 0) goto next;
    e = func_0207b8dc(t, 0, 0);
    e->f10 = n->f10;
    e->h18 = (u8)(n->h14 | ((n->b0 || n->b2) ? 0x80 : 0));
    e->h1c = 0;
    if (n->b0) {
        e->b1b |= 0x80;
        func_02062f00(e->f10, 5, 0);
        c->l10 = func_020415a0(c->l10, n);
        goto next;
    }
    if ((e->h18 & 0x7f) == 0 && !chk400(e) && chk1(e) && !n->b2) goto work;
    if (!n->b3) goto next;
work:
    e->h1c = func_02070478(g + 0xc400, 4, 0x4007, data_0211c8f4, e->f10);
    if (e->h1c != 0) {
        func_020f1358(e->h1c, 1);
        n = func_020427b8(0x20);
        func_02009594(n, 0, 0x20);
        ((Z *)n)->h10 = e->h1c;
        ((Z *)n)->b1c = 0;
        *(u32 *)(b + 0x18) = func_020415a0(*(u32 *)(b + 0x18), n);
    }
next:
    n = m;
c3:
    if (n != 0) goto b3;
}
