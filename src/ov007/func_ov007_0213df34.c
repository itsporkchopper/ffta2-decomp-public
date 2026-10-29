#include "types.h"
typedef struct { u16 w; u8 v; } E;
typedef struct { u8 id, val; } P;
typedef struct {
    u8 f0;
    u32 f4;
    u8 f8;
    E e[2];
    u8 cnt2;
    P p[4];
    u8 cnt3;
    u8 arr[2];
} R;
extern u32 (data_ov007_02142970[]);
extern u8 *func_020cb288(u32 a);
extern void func_02009594(void *p, u32 v, u32 n);
extern s32 func_020f4f40(u32 a, u32 b);
extern u32 func_ov007_02136304(R *r);
extern u8 *func_020bd270(void);
extern s32 func_ov007_0213df14(u32 a);
extern void func_02009650(void *src, void *dst, u32 n);

#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_loop_invariants off
u32 func_ov007_0213df34(u32 a, void *out, s32 flag)
{
    u8 *d;
    R r;
    u8 q[4];
    u16 w[2];
    u8 b2[2];
    u8 s[2];
    u32 ret;
    s32 i;
    s32 k;
    u32 c1, c2;

    d = func_020cb288(a);
    func_02009594(&r, 0, 0x20);
    if (d[0] == 4) r.f0 = 1;
    r.f4 = func_020f4f40(a, data_ov007_02142970[1]);
    i = r.f8 = 0;
    w[0] = *(u16 *)(d + 0x14);
    w[1] = *(u16 *)(d + 0x18);
    b2[0] = d[0x16];
    b2[1] = d[0x1a];
    {
        u8 *ew = (u8 *)&r.e[0].w;
        u8 *ev = &r.e[0].v;
        goto c1;
    b1:
        if (b2[i] != 0) {
            *(u16 *)(ew + r.f8 * 4) = w[i];
            ev[r.f8 * 4] = b2[i];
            r.f8++;
        }
        i++;
    c1:
        if (i < 2) goto b1;
    }

    i = 0;
    r.cnt2 = 0;
    q[0] = d[0x1c];
    q[1] = d[0x1d];
    q[2] = d[0x1e];
    q[3] = d[0x1f];
    {
        u8 *pi = &r.p[0].id;
        u8 *pv = &r.p[0].val;
        goto c2;
    b2_:
        {
            s8 t;
            pi[r.cnt2 * 2] = i;
            pv[r.cnt2 * 2] = q[i];
            t = r.cnt2 + 1;
            r.cnt2 = t;
            if (t == 4) goto e2;
            i++;
        }
    c2:
        if ((u32)i < 4) goto b2_;
    }
e2:
    i = 0;
    *(volatile u8 *)&r.cnt3 = 0;
    s[0] = d[0x2f];
    s[1] = d[0x30];
    goto c3;
b3:
    if (s[i] != 0) {
        r.arr[r.cnt3] = s[i];
        r.cnt3++;
    }
    i++;
c3:
    if (i < 2) goto b3;

    ret = func_ov007_02136304(&r);
    if (flag != 0) {
        if (r.f0 == 1) {
            i = *(u16 *)(func_020bd270() + 0x2500 + 0xe0);
        } else {
            i = *(s32 *)(func_020bd270() + 0x2000 + 0x5dc);
        }
        c1 = 0;
        if (i >= (s32)r.f4) r.f4 = -1;
        {
            u8 *ew1;
            u8 *ev;
            u8 *ew;
            u8 *ev1;
            ew1 = (u8 *)&r.e[1].w;
            ew = (u8 *)&r.e[0].w;
            ev1 = &r.e[1].v;
            ev = &r.e[0].v;
            i = r.f8 - 1;
            goto cj1;
        bj1:
            if (func_ov007_0213df14(*(u16 *)(ew + i * 4)) < ev[i * 4]) goto inc1;
            k = i;
            goto ck1;
        bk1:
            *(u16 *)(ew + k * 4) = *(u16 *)(ew1 + k * 4);
            ev[k * 4] = ev1[k * 4];
            k++;
        ck1:
            if (k < r.f8 - 1) goto bk1;
            goto nx1;
        inc1:
            c1 = (u8)(c1 + 1);
        nx1:
            i--;
        cj1:
            if (i >= 0) goto bj1;
        }
        r.f8 = c1;
        q[0] = func_020bd270()[0x2000 + 0x5e4];
        q[1] = func_020bd270()[0x2000 + 0x5e5];
        q[2] = func_020bd270()[0x2000 + 0x5e6];
        q[3] = func_020bd270()[0x2000 + 0x5e7];
        c2 = c1 = 0;
        {
            u8 *pi1 = &r.p[1].id;
            u8 *pi = &r.p[0].id;
            u8 *pv1 = &r.p[1].val;
            u8 *pv = &r.p[0].val;
            i = r.cnt2 - 1;
            goto cj2;
        bj2:
            if (pv[i * 2] != 0) {
                c2 = (u8)(c2 + 1);
            } else {
                k = i;
                goto ck2;
            bk2:
                pi[k * 2] = pi1[k * 2];
                pv[k * 2] = pv1[k * 2];
                k++;
            ck2:
                if (k < r.cnt2 - 1) goto bk2;
            }
            if (q[pi[i * 2]] < pv[i * 2]) c1 = (u8)(c1 + 1);
            i--;
        cj2:
            if (i >= 0) goto bj2;
        }
        if (c1 == 0) c2 = 0;
        r.cnt2 = c2;
        r.cnt3 = 0;
    }
    if (out != 0) func_02009650(&r, out, 0x20);
    return ret;
}
