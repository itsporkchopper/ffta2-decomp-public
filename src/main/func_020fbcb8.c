#include "types.h"
extern void *func_020fadf0(void *);
extern void *func_020fadf8(void *);
extern void func_020fa81c(void *, u32, u32);
void func_020fbcb8(void *o, u32 x)
{
    void *p = func_020fadf0(o);
    goto cond;
body:
    func_020fa81c(p, x, 1);
    p = func_020fadf8(p);
cond:
    if (p != 0) goto body;
}
