#pragma opt_lifetimes off
#pragma opt_propagation off
#include "types.h"

typedef struct { u32 a, b; } P2;
typedef struct { u16 lo; u16 hi; P2 pt; } Q;

extern s32 UnitData_GetProperty(s32 a, s32 b, s32 c);
extern s32 Unit_GetDataProperty(s32 a, s32 b);
extern Q *func_020cb02c(s32 i);
extern void func_020b7ffc(void *src, P2 *dst);
extern s32 BitArray_Test(P2 *p, s32 b);
extern s32 func_020b801c(s32 a, s32 b, s32 c);

s32 func_020b80c8(s32 a, s32 b, s32 c, s32 d, s32 e, s32 *f)
{
    P2 tmp;
    s32 k;
    Q *q;
    s32 i;
    s32 flag;
    s32 sel;
    u32 one;
    s32 j;
    P2 *tp;

    one = 1;
    sel = 0x60;
    if (b == 0 || d == 0) {
        return 0;
    }
    flag = UnitData_GetProperty(0, d, 0x8a);
    if (a != 0) {
        sel = (u8)Unit_GetDataProperty(a, 0x7a);
    }
    k = e;
    i = one;
    tp = &tmp;
    goto cond;
body:
    if (sel == 0x5e) {
        if (i != 0x5e) goto next;
    } else {
        if (i == 0x5e) goto next;
    }
    q = func_020cb02c(i);
    func_020b7ffc(&q->pt, tp);
    if (BitArray_Test(tp, b) == 0) goto next;
    if (flag != 0) {
        if (func_020b801c(b, c, (u8)i) == 0) goto next;
    }
    j = q->lo;
    goto jcond;
jbody:
    if (j == k) {
        if (sel == i) {
            if (f != 0) {
                *f = 1;
            }
        }
        return one;
    }
    j++;
jcond:
    if (j <= ((volatile Q *)q)->hi) goto jbody;
next:
    i++;
cond:
    if (i < 0x60) goto body;
    return 0;
}
