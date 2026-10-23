#include "types.h"
typedef struct { u32 a : 4; u32 b : 4; u32 c : 4; u32 d : 4; u32 e : 1; u32 f : 1; u32 g : 1; u32 h : 3; } W;
extern W *func_020bcacc(void);
extern s32 func_020faa2c(W **, W **);
extern void func_020110d0(void *, u32, u32, void *, u32);
void func_020faa60(u32 idx)
{
    W *ptrs[8];
    W **p;
    W **q;
    W *w = func_020bcacc();
    s32 i, n;
    n = i = 0;
    p = ptrs;
    goto c1;
b1:
    if (w->e != 0 && w->d == idx) {
        p[n++] = w;
    }
    i++;
    w++;
c1:
    if (i < 0x18) goto b1;
    func_020110d0(ptrs, n, 4, func_020faa2c, 0);
    i = 0;
    q = ptrs;
    goto c2;
b2:
    q[i]->h = (u8)i;
    i++;
c2:
    if (i < n) goto b2;
}
