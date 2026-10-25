#include "types.h"
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_propagation off
#pragma opt_strength_reduction off
typedef struct N { struct N *next; u8 p0[0xc]; u16 h10; } N;
typedef struct { u16 a; u16 b; } P;
typedef struct { u8 a, b; } Pr;
extern void func_020fa95c(u8 *a, u8 *b, u8 *c);
extern s32 func_020b4e18(u32 a, s32 b);
extern N **func_020c9ef4(u8 *s);
extern s32 func_020456c8(u32 a);
extern s32 func_02049d5c(void);
extern void func_0208a780(void *a, void *b, s32 c, s32 d, void *e);
extern s32 func_020c89b4(void *a, void *b);
extern u8 *func_020672ec(void);
extern u8 *func_0205d828(u8 *p, u32 id);
extern u32 func_020b5424(u32 id, u32 k);
extern s32 func_020c4200(u8 *s, s32 k, u32 n);
extern void func_020c41a4(u8 *s, s32 i, u8 *r, u8 *q);
extern s32 func_02044308(u32 a, u32 b);
extern u32 func_0205d774(u32 a, u32 b);
extern s32 func_020fae00(u8 *p, u32 a, u32 b);
extern u32 func_0205ea6c(u32 a, s32 b);
extern s32 func_02045f50(u8 *p, u32 a, u32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h);
extern void func_020c60ec(u8 *s);
extern void func_020c60fc(u8 *s);
extern s32 func_020c09ec(u8 *h, u32 a, u32 b, u32 c);
static inline BOOL chk(u32 p) { return (func_020b4e18(p, 8) & 1) != 0; }
s32 func_020c89d4(u8 *self, u16 *a, s32 b, s32 c, u8 *s0, u8 *s1, s32 s2)
{
    P arr[0x20];
    struct { u8 v3c, v3d, v3e, py, px, y, x, f43, f44; u8 tmp[0x65]; } L;
    s32 total;
    s32 m;
    s32 cnt;
    s32 k;
    u32 lm;
    u16 id;
    u32 q;
    s32 j;
    u8 *tab;
    u8 *w;
    u8 *h;
    s32 cnt2;
    N *n;
    u8 *p;
    L.f44 = 0xff;
    L.f43 = 0xff;
    func_020fa95c(&L.v3e, &L.v3d, &L.v3c);
    if (chk(*(u32 *)self)) {
        if (L.v3d >= 8) return 0;
    } else if (!chk(*(u32 *)self)) {
        if (L.v3e >= 8) return 0;
    }
    if (s1 == 0 || (*(u32 *)(self + 0x11008) & 2) == 0) {
        if (s0 == 0 || (*(u32 *)(self + 0x11008) & 1) == 0) return 0;
    }
    cnt = 0;
    n = *func_020c9ef4(self);
    goto cn;
bn:
    if (func_020456c8(n->h10) != 0) {
        arr[cnt].a = n->h10;
        arr[cnt].b = func_02049d5c();
        cnt++;
    }
    n = n->next;
cn:
    if (n != 0) goto bn;
    if (cnt == 0) return 0;
    func_0208a780(L.tmp, arr, 4, cnt, func_020c89b4);
    h = func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, *(u32 *)self);
    lm = func_020b5424(*(u32 *)self, 0x34);
    total = func_020c4200(self, b, 1);
    tab = self + 8 + 0x10000;
    m = 0;
    goto cm;
bm:
    func_020c41a4(self, m, &L.x, &L.y);
    if (func_02044308(L.x, L.y) == 0) goto nm;
    q = func_0205d774(L.x, L.y);
    if (s0 != 0) {
        s0[0] = L.x;
        s0[1] = L.y;
    }
    if (func_020fae00(func_020672ec() + 0x328 + 0xc400, L.x, L.y) != 0) goto nm;
    if (*(u32 *)self == q) {
        if ((*(u32 *)(self + 0x11008) & 2) == 0) goto nm;
    } else if (q != 0) goto nm;
    k = 0;
    goto ck;
bk:
    id = arr[k].a;
    cnt2 = func_02045f50(tab, *(u32 *)self, func_0205ea6c(*(u32 *)self, 0), id, 0x10, L.x, L.y, (s8)L.x, (s8)L.y);
    if (cnt2 == 0) goto nk;
    func_020c60ec(self);
    w = self + 0x80 + *(s32 *)(self + 0x74) * 0x802;
    j = 0;
    *(u16 *)(w + 0x800) = j;
    goto cj;
bj:
    p = tab + j * 2;
    if (s1 == 0 || (*(u32 *)(self + 0x11008) & 2) == 0) {
        if (p[0] != self[4] || p[1] != self[5]) goto nj;
    }
    ((u16 *)w)[(*(u16 *)(w + 0x800))++] = self[8] * p[1] + p[0];
nj:
    j++;
cj:
    if (j < cnt2) goto bj;
    if (*(u16 *)(w + 0x800) == 0) {
        func_020c60fc(self);
        goto nk;
    }
    func_020c4200(self, c, 0);
    j = 0;
    w += 0x800;
    goto cj2;
bj2:
    func_020c41a4(self, j, &L.px, &L.py);
    if (func_020c09ec(h, L.px, L.py, (u16)lm) != 0) {
        if (s1 != 0 && (*(u32 *)(self + 0x11008) & 2)) {
            s1[0] = L.px;
            s1[1] = L.py;
            if (s0 == 0 || (*(u32 *)(self + 0x11008) & 1) == 0) {
                if (L.px == self[4] && L.py == self[5]) {
                    func_020c60fc(self);
                    return 0;
                }
                func_020c60fc(self);
                return 3;
            }
            if (L.px == self[4] && L.py == self[5]) {
                *a = id;
                func_020c60fc(self);
                return 2;
            }
            *a = id;
            func_020c60fc(self);
            return 1;
        }
        if (L.px == self[4] && L.py == self[5]) {
            *a = id;
            func_020c60fc(self);
            return 2;
        }
    } else {
        if (L.f43 == 0xff && func_020c09ec(h, L.px, L.py, 0xff) != 0) {
            L.f43 = L.px;
            L.f44 = L.py;
        }
    }
nj2:
    j++;
cj2:
    if (j < *(u16 *)w) goto bj2;
    func_020c60fc(self);
nk:
    k++;
ck:
    if (k < cnt) goto bk;
nm:
    m++;
cm:
    if (m < total || m < s2) goto bm;
    if (L.f43 != 0xff && s1 != 0 && (*(u32 *)(self + 0x11008) & 2)) {
        *(Pr *)s1 = *(Pr *)&L.f43;
        return 3;
    }
    return 0;
}
