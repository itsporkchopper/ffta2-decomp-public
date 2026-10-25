#include "types.h"
#pragma opt_propagation off
#pragma opt_strength_reduction off
extern void func_020915b8();
extern u8 *func_0209157c();
extern void func_02009594();
void func_02094eb4(u32 a, u8 b, u8 c, u8 d, u8 e)
{
    s8 cur;
    u8 *p;
    u8 *q;
    s8 r1;
    s8 r2;
    s32 n;
    s32 dist;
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
            { s32 bx = (s8)b;
            goto c1;
        b1:
            q = p + n * 4;
            q[2] = b;
            q[3] = cur;
            r1 = bx;
            r2 = cur;
            n++;
            cur--;
        c1:
            if (cur >= e) goto b1;
            }
        } else {
            { s32 bx = (s8)b;
            goto c2;
        b2:
            q = p + n * 4;
            q[2] = b;
            q[3] = cur;
            r1 = bx;
            r2 = cur;
            n++;
            cur++;
        c2:
            if (cur <= e) goto b2;
            }
        }
    } else {
    e = c;
    if (c == e) {
        dist = d - b;
        if (dist < 0) dist = -dist;
        if (dist > 15) return;
        cur = b;
        if (b > d) {
            { s32 cx = (s8)c;
            goto c3;
        b3:
            q = p + n * 4;
            q[2] = cur;
            q[3] = c;
            r1 = cur;
            r2 = cx;
            n++;
            cur--;
        c3:
            if (cur >= d) goto b3;
            }
        } else {
            { s32 cx = (s8)c;
            goto c4;
        b4:
            q = p + n * 4;
            q[2] = cur;
            q[3] = c;
            r1 = cur;
            r2 = cx;
            n++;
            cur++;
        c4:
            if (cur <= d) goto b4;
            }
        }
    }
    }
    q = p + n * 4;
    q[2] = r1;
    q[3] = r2;
    q[1] = 0xff;
}
