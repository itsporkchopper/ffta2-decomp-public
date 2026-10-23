#include "types.h"
typedef struct { u8 b0; u8 b1; u8 b2; u8 b3; } C;
typedef struct { u8 p[0xb]; u8 b; u8 p2[0x14]; u32 bits; } R;
typedef struct { u32 u; u8 b4; u8 b5; u8 p6[2]; u8 b8; u8 b9; } O;
extern u16 *func_020c0d74(void);
extern u8 *func_020672ec(void);
extern u32 func_0205d828(u8 *g, u32 u);
extern s32 func_020c0e98(O *o, u32 a, u32 b);
extern s32 func_020b5424(u32 u, s32 v);
extern s32 func_0205d368(u8 *buf, u32 a, u32 x, u32 y);
extern s32 func_0205ea6c(u32 u, s32 v);
extern R *func_020cb068(u32 b);
extern s32 func_020c0300(u32 u, u32 b, u32 x, u32 y);
extern C *func_020c2910(O *o, u32 x, u32 y);
extern s32 func_02045f50(u8 *p, u32 u, s32 r, u32 b, s32 f, s32 a, s32 c, s32 d, s32 e);
extern s32 func_020c09ec(u32 q, u32 x, u32 y, s32 z);
extern s32 func_02046ec4(u32 b);
extern u32 func_020c0c70(u32 u, u32 x, u32 y, u32 bx, u32 by);
extern s32 func_020c0934(u8 *p, s32 n, u32 a);
extern s32 func_020c0fa0(O *o, u8 *p, s32 n, u32 b, u32 x, u32 y, s32 z);
extern s32 func_020c0d8c(O *o, u32 w);
s32 func_020c4364(O *o, u32 a, u32 b)
{
    u16 *t = func_020c0d74();
    u32 q = func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, o->u);
    s32 sx, sy, ax, ay, cnt1, r, n, i;
    R *rr;
    u8 buf[0x20];
    if (func_020c0e98(o, a, b) <= 0) return 0;
    sx = func_020b5424(o->u, 0x2e) & 0xff;
    sy = func_020b5424(o->u, 0x2f) & 0xff;
    ax = func_020b5424(a, 0x2e) & 0xff;
    ay = func_020b5424(a, 0x2f) & 0xff;
    cnt1 = func_0205d368(buf, a, ax, ay);
    r = func_0205ea6c(o->u, 0);
    n = o->b8 * o->b9;
    for (i = 0; i < n; i++) ((u8 *)o)[0x1100e + i * 4] = 0;
    t[0x400] = 0;
    rr = func_020cb068(b);
    if (a != o->u) {
        if (rr->b == 5) {
            u32 y, x;
            for (y = 0; y < o->b9; y++) {
                for (x = 0; x < o->b8; x++) {
                    if (func_020c0300(o->u, b, (u8)x, (u8)y) != 0) {
                        C *e = func_020c2910(o, (u8)x, (u8)y);
                        e->b2 = 255 - e->b0;
                        t[t[0x400]] = o->b8 * y + x;
                        t[0x400]++;
                    }
                }
            }
        } else {
            u8 *p6 = (u8 *)o + 8 + 0x10000;
            u8 *p7 = (u8 *)o + 8 + 0x10800;
            s32 ii;
            for (ii = 0; ii < cnt1; ii++) {
                s32 ax2 = buf[ii * 2];
                s32 ay2 = buf[ii * 2 + 1];
                s32 cnt2 = func_02045f50(p6, o->u, r, b, 0x10, ax2, ay2, (s8)sx, (s8)sy);
                s32 j;
                for (j = 0; j < cnt2; j++) {
                    s32 cnt3;
                    if (func_020c09ec(q, p6[j * 2], p6[j * 2 + 1], 0xff) == 0) continue;
                    cnt3 = func_02045f50(p7, o->u, r, b, 1, p6[j * 2], p6[j * 2 + 1], (s8)ax2, (s8)ay2);
                    if (func_02046ec4(b) == 0 || (rr->bits & 0x1000) == 0) {
                        u32 c = func_020c0c70(o->u, ax2, ay2, o->b4, o->b5);
                        s32 k;
                        u32 w;
                        if (c == 0) continue;
                        if ((rr->bits & 2) == 0 && c == o->u) continue;
                        if (func_020c0934(p7, cnt3, a) == 0) continue;
                        k = func_020c0fa0(o, p7, cnt3, b, p6[j * 2], p6[j * 2 + 1], 0);
                        if (k == 0) continue;
                        func_020c2910(o, ax2, ay2)->b2 = k;
                        w = (u16)(o->b8 * ay2 + ax2);
                        if (func_020c0d8c(o, w) != 0) continue;
                        t[t[0x400]] = w;
                        t[0x400]++;
                        break;
                    } else {
                        s32 m;
                        for (m = 0; m < cnt3; m++) {
                            s32 c3 = func_02045f50((u8 *)o + 8 + 0x10c00, o->u, r, b, 1, p6[j * 2], p6[j * 2 + 1], (s8)p7[m * 2], (s8)p7[m * 2 + 1]);
                            s32 k;
                            u32 w;
                            if (c3 == 0) continue;
                            if (func_020c0934((u8 *)o + 8 + 0x10c00, c3, a) == 0) continue;
                            k = func_020c0fa0(o, (u8 *)o + 8 + 0x10c00, c3, b, p6[j * 2], p6[j * 2 + 1], 0);
                            if (k == 0) continue;
                            func_020c2910(o, p7[m * 2], p7[m * 2 + 1])->b2 = k;
                            w = (u16)(o->b8 * p7[m * 2 + 1] + p7[m * 2]);
                            if (func_020c0d8c(o, w) != 0) continue;
                            t[t[0x400]] = w;
                            t[0x400]++;
                        }
                    }
                }
            }
        }
    }
    return t[0x400] != 0;
}
