#pragma opt_lifetimes off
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
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern s32 func_020f4f40(u32 a, u32 b);
extern u32 func_ov007_02136304(R *r);
extern u8 *func_020bd270(void);
extern s32 func_ov007_0213df14(u32 a);
extern void MI_CpuCopy8(void *src, void *dst, u32 n);

#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_rotateloops off
u32 MenuWidget_BuildEntryGroupDisplayData(u32 a, void *out, s32 flag)
{
    R r;
    u8 q[4];
    u16 w[2];
    u8 b2[2];
    u8 s[2];
    u8 *d;
    u32 ret;
    signed long i;
    s32 k;
    u32 c1, c2;

    d = func_020cb288(a);
    MI_CpuFill8(&r, 0, 0x20);
    if (d[0] == 4) r.f0 = 1;
    r.f4 = func_020f4f40(a, data_ov007_02142970[1]);
    r.f8 = 0;
    i = 0;
    w[0] = *(u16 *)(d + 0x14);
    w[1] = *(u16 *)(d + 0x18);
    b2[0] = d[0x16];
    b2[1] = d[0x1a];
    for (; i < 2; i++) {
        if (b2[i] != 0) {
            r.e[r.f8].w = w[i];
            r.e[r.f8].v = b2[i];
            r.f8++;
        }
    }
    r.cnt2 = 0;
    i = 0;
    q[0] = d[0x1c];
    q[1] = d[0x1d];
    q[2] = d[0x1e];
    q[3] = d[0x1f];
    for (; (u32)i < 4; i++) {
        r.p[r.cnt2].id = i;
        r.p[r.cnt2].val = q[i];
        r.cnt2++;
        if (r.cnt2 == 4) break;
    }
    r.cnt3 = 0;
    i = 0;
    s[0] = d[0x2f];
    s[1] = d[0x30];
    for (; i < 2; i++) {
        if (s[i] != 0) {
            r.arr[r.cnt3] = s[i];
            r.cnt3++;
        }
    }
    ret = func_ov007_02136304(&r);
    if (flag != 0) {
        (r.f0 == 1) ? (i = *(u16 *)(func_020bd270() + 0x25e0)) : (i = *(s32 *)(func_020bd270() + 0x25dc));
        if (i >= (s32)r.f4) r.f4 = -1;
        c1 = 0;
        for (i = r.f8 - 1; i >= 0; i--) {
            if (func_ov007_0213df14(r.e[i].w) >= r.e[i].v) {
                for (k = i; k < r.f8 - 1; k++) {
                    r.e[k].w = (r.e + 1)[k].w;
                    r.e[k].v = (r.e + 1)[k].v;
                }
            } else {
                c1 = (u8)(c1 + 1);
            }
        }
        r.f8 = c1;
        q[0] = func_020bd270()[0x25e4];
        q[1] = func_020bd270()[0x25e5];
        q[2] = func_020bd270()[0x25e6];
        q[3] = func_020bd270()[0x25e7];
        c2 = c1 = 0;
        for (i = r.cnt2 - 1; i >= 0; i--) {
            if (r.p[i].val != 0) {
                c2 = (u8)(c2 + 1);
            } else {
                for (k = i; k < r.cnt2 - 1; k++) {
                    r.p[k].id = (r.p + 1)[k].id;
                    r.p[k].val = (r.p + 1)[k].val;
                }
            }
            if (q[r.p[i].id] < r.p[i].val) c1 = (u8)(c1 + 1);
        }
        if (c1 == 0) c2 = 0;
        r.cnt2 = c2;
        r.cnt3 = 0;
    }
    if (out != 0) MI_CpuCopy8(&r, out, 0x20);
    return ret;
}
