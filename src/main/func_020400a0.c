#include "types.h"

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
    Q *q;
    u32 flags, st, h;
    s32 i;
    s32 r8;
    V v;

    if (func_02040054(a) == 0) {
        return ret;
    }
    if (g != 0) {
        func_0204007c(a, d, c);
    }
    flags = a->f144;
    q = a->f150;
    st = flags;
    if (a->f142 > 1) {
        st = flags ^ 2;
    }
    h = (flags & 0x80000) != 0;
    for (; q != 0; q = q->next) {
        u32 fl = st;
        u32 t;
        r8 = 0;
        if (e != 0 && (q->f3f & 1) == 0) {
            r8 = 1;
        }
        if ((q->f10 & 1) == 0) continue;
        t = fl ^ (q->f10 & 0xe00006);
        fl = (t & ~0x2000000) | (q->f10 & 0x2000000);
        if (func_02040740(a->f148) != 0) {
            fl &= ~6;
        }
        for (i = 0; i < a->f140; i++) {
            u32 r1 = a->e[0].f1c;
            u32 r9, r2, lr, ip, r3;
            if (i > 0) {
                if ((a->f144 & 0x10000) != 0 || (a->e[i].f36 & 2) != 0) {
                    r1 = a->e[i].f1c;
                }
                fl &= ~0x40;
            }
            v.x = q->f20;
            v.y = q->f22;
            v.z = q->f24;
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
                {
                    u32 res = func_0203f708(&a->e[i], r1, r2, &v, fl, q->f44, r3, q->f38, q->f39,
                                            q->f30, q->f34, q->f3c, r9, (u16 *)((u8 *)q + 0x26), lr, ip);
                    if (i != 0) {
                        ret = res;
                    }
                }
            }
        }
    }
    return ret;
}
