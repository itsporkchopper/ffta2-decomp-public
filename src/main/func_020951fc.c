#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off
extern u8 *func_0209157c();
extern void func_02095120();
extern void func_02009650();
extern void func_02009594();
extern s32 func_020950f0();
extern void func_020915b8();
typedef struct { u8 a, b, c, d; } E;
typedef struct { u8 f0, f1; E b2[16]; E b1[16]; } L;
void func_020951fc(u32 a, u32 b, u32 c)
{
    L l;
    E *s;
    E *t;
    E *p;
    E *q1;
    E *q2;
    E *d1;
    E *s1;
    E *s2;
    E *d2;
    E *s3;
    E *d3;
    s32 n;
    s32 e1;
    s32 e2;
    s32 i;
    s = (E *)func_0209157c(b);
    t = (E *)func_0209157c(c);
    func_02095120(&l, s, t);
    func_02009650(s, l.b1, 0x40);
    func_02009650(t, l.b2, 0x40);
    p = (E *)func_0209157c(a);
    func_02009594(p, 0, 0x40);
    e1 = func_020950f0(l.b1);
    e2 = func_020950f0(l.b2);
    n = 0;
    if (l.f0 == 0) {
        i = e1 - 1;
        goto c1;
    b1:
        q1 = l.b1;
        s1 = &q1[i];
        d1 = &p[n];
        n++;
        d1->c = s1->c;
        d1->d = s1->d;
        i--;
    c1:
        if (i >= 0) goto b1;
    } else {
        func_02009650(l.b1, &p[n], e1 * 4);
        n += e1;
    }
    if (l.f1 == 0) {
        func_02009650(&l.b2[1], &p[n], e2 * 4 - 1);
        n += e2 - 1;
    } else {
        i = e2 - 2;
        goto c2;
    b2:
        q2 = l.b2;
        s2 = &q2[i];
        d2 = &p[n];
        n++;
        d2->c = s2->c;
        d2->d = s2->d;
        i--;
    c2:
        if (i >= 0) goto b2;
    }
    s3 = &p[n - 1];
    d3 = &p[n];
    d3->c = s3->c;
    d3->d = s3->d;
    d3->b = 0xff;
    func_020915b8(a);
}
