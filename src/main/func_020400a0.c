#include "types.h"
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_strength_reduction off


typedef struct { s16 x, y, z; } V;
typedef struct Q {
    struct Q *next; u8 p0[0xc]; u32 f10; u8 p1[0xc]; u16 f20, f22, f24; u8 p2[0x30 - 0x26];
    u32 f30, f34; s8 f38, f39, f3a, f3b; u16 f3c; u8 f3e, f3f; s16 f40; u8 p3[2]; u16 f44; u8 p4[2]; u32 f48;
} Q;
typedef struct {
    u8 p0[0x1c]; u32 f1c; u8 p1[0x36 - 0x20]; u16 f36; u8 p2[0x44 - 0x38];
} E;
typedef struct {
    u8 p0[0x30]; E e[4]; u8 p1[0x140 - 0x30 - 4 * 0x44]; s16 f140; u8 f142; u8 p3; u32 f144; u16 f148; u8 p5[6]; Q *f150;
} A;

extern s32 func_02040054(A *a);
extern s32 func_0204007c(A *a, u32 b, u32 c);
extern s32 func_02040740(u32 v);
extern u32 func_0203f708(E *x, u32 a, u32 b, V *v, u32 flags, u32 f44, u32 f3e, s32 f38, s32 f39,
                         u32 f30, u32 f34, u32 f3c, u32 r9, u16 *p, s32 lr, u32 ip);

u32 func_020400a0(A *a, u32 ret, u32 c, u32 d, u32 e, u32 f, u32 g)
{
    s32 i;
    u32 fl;
    Q *q;
    s32 r8;
    u32 st;
    u32 h;
    u32 t;
    V v;

    if (func_02040054(a) == 0) {
        return ret;
    }
    if (g != 0) {
        func_0204007c(a, d, c);
    }
    t = a->f144;
    q = a->f150;
    fl = t;
    if (a->f142 > 1) {
        fl = t ^ 2;
    }
    if (t & 0x80000) h = 1; else h = 0;
    st = fl;
    goto qcond;
qbody:
    fl = st;
    t = 0;
    if (q->f3f & 1) t = 1;
    if (e != 0 && t == 0) r8 = 1; else r8 = 0;
    t = q->f10;
    if ((t & 1) == 0) goto qnext;
    fl = (fl ^ (t & 0xe00006)) & ~0x2000000;
    fl |= t & 0x2000000;
    if (func_02040740(a->f148) != 0) {
        fl &= ~6;
    }
    i = 0;
    goto icond;
ibody:
    {
        u32 r1 = a->e[0].f1c;
        u32 r9, r2, lr, ip, r3;
        if (i > 0) {
            u32 b;
            if ((a->f144 & 0x10000) != 0 || (a->e[i].f36 & 2) != 0) b = 1; else b = 0;
            if (b != 0) r1 = a->e[i].f1c;
            fl &= ~0x40;
        }
        v = *(V *)&q->f20;
        v.x = v.x + q->f3a;
        v.y = v.y + q->f3b;
        if (e != 0) {
            v.z = v.z + q->f40;
        }
        r3 = q->f3e;
        if (r3 != 0) {
            ip = r8 != 0 ? 0x80000 : 0x1000;
            if (r8 != 0) {
                lr = q->f40 + (g != 0 ? q->f48 - 5 : 0);
            } else {
                lr = f;
            }
            r9 = i == 0 ? h : 0;
            r2 = i == 0 ? q->f48 : ret;
            r2 = func_0203f708(&a->e[i], r1, r2, &v, fl, q->f44, r3, q->f38, q->f39,
                               q->f30, q->f34, q->f3c, r9, (u16 *)((u8 *)q + 0x26), lr, ip);
            if (i != 0) {
                ret = r2;
            }
        }
    }
    i++;
icond:
    if (i < a->f140) goto ibody;
qnext:
    q = q->next;
qcond:
    if (q != 0) goto qbody;
    return ret;
}
