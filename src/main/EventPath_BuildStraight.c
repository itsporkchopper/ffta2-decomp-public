#include "types.h"
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
extern void func_020915b8();
extern u8 *EventPath_GetBuffer();
extern void MI_CpuFill8();
void EventPath_BuildStraight(u32 a, u8 b, u8 c, u8 d, u8 e)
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
    p = EventPath_GetBuffer(a);
    MI_CpuFill8(p, 0, 0x40);
    n = 0;
    r2 = 0;
    r1 = 0;
    if (b == d) {
        dist = e - c;
        if (dist < 0) dist = -dist;
        if (dist > 15) return;
        if (c > e) {
            { cur = c;
            goto c1;
        b1:
            q = p + n * 4;
            q[2] = b;
            q[3] = cur;
            r1 = b;
            r2 = cur;
            n++;
            cur--;
        c1:
            if (cur >= e) goto b1;
            }
        } else {
            { cur = c;
            goto c2;
        b2:
            q = p + n * 4;
            q[2] = b;
            q[3] = cur;
            r1 = b;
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
        if (b > d) {
            { cur = b;
            goto c3;
        b3:
            q = p + n * 4;
            q[2] = cur;
            q[3] = c;
            r1 = cur;
            r2 = c;
            n++;
            cur--;
        c3:
            if (cur >= d) goto b3;
            }
        } else {
            { cur = b;
            goto c4;
        b4:
            q = p + n * 4;
            q[2] = cur;
            q[3] = c;
            r1 = cur;
            r2 = c;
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
