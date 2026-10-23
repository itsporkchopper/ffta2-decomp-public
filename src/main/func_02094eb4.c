#pragma opt_lifetimes off
#include "types.h"
#pragma opt_strength_reduction off
extern void func_020915b8();
extern u8 *func_0209157c();
extern void func_02009594();
void func_02094eb4(u32 a, u8 b, u8 c, u8 d, u8 e)
{
    s32 bb;
    u8 *q;
    u8 *p;
    s32 r1;
    s32 r2;
    s32 dist;
    s8 cur;
    s32 n;
    if (b != d && c != e) return;
    if (b == d && c == e) return;
    func_020915b8(a);
    p = func_0209157c(a);
    func_02009594(p, 0, 0x40);
    n = 0;
    r2 = n;
    r1 = n;
    if (b == d) {
        dist = e - c;
        if (dist < 0) dist = -dist;
        if (dist > 15) return;
        cur = c;
        if (c > e) {
            bb = (s8)b;
            goto c1;
        b1:
            q = (u8 *)p + n * 4;
            q[2] = b;
            q[3] = cur;
            r1 = bb;
            r2 = cur;
            n++;
            cur = cur - 1;
        c1:
            if (cur >= e) goto b1;
        } else {
            bb = (s8)b;
            goto c2;
        b2:
            q = (u8 *)p + n * 4;
            q[2] = b;
            q[3] = cur;
            r1 = bb;
            r2 = cur;
            n++;
            cur = cur + 1;
        c2:
            if (cur <= e) goto b2;
        }
    } else if (c == e) {
        dist = d - b;
        if (dist < 0) dist = -dist;
        if (dist > 15) return;
        cur = b;
        if (b > d) {
            bb = (s8)c;
            goto c3;
        b3:
            q = (u8 *)p + n * 4;
            q[2] = cur;
            q[3] = c;
            r1 = cur;
            r2 = bb;
            n++;
            cur = cur - 1;
        c3:
            if (cur >= d) goto b3;
        } else {
            bb = (s8)c;
            goto c4;
        b4:
            q = (u8 *)p + n * 4;
            q[2] = cur;
            q[3] = c;
            r1 = cur;
            r2 = bb;
            n++;
            cur = cur + 1;
        c4:
            if (cur <= d) goto b4;
        }
    }
    q = (u8 *)p + n * 4;
    q[2] = r1;
    q[3] = r2;
    q[1] = 0xff;
}
