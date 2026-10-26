#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#include "types.h"
typedef struct { u16 id; s8 b2; s8 b3; } E;
extern E *func_020f1234(u32, s32 *);
extern void func_02009650(void *, void *, u32);
extern void func_02009594(void *, u32, u32);
void func_020f12a4(u32 a)
{
    s32 n;
    E *p;
    s32 i;
    E *q;
    s32 z;
    s32 cnt;
    p = func_020f1234(a, &n);
    cnt = 0;
    q = p;
    i = 0;
    goto c1;
b1: if (q->b3 > 0) cnt++;
    i++;
    q++;
c1: if (i < n) goto b1;
    if (cnt == 0) return;
    z = 0;
    i = 0;
    goto c2;
b2: {
        E *e = &p[i];
        if (e->b3 != 0) {
            i++;
        } else {
            func_02009650(&p[i + 1], e, (n - (i + 1 + z)) * 4);
            z++;
            func_02009594(&p[n - z], 0, 4);
        }
    }
c2: if (i < cnt) goto b2;
}
