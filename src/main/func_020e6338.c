#include "types.h"
extern void *func_020e33bc(void *a, void *b);
extern void *func_020b1cfc(s32 a, s32 b, void *c, void *d);
extern void func_020e34a4(void);
void *func_020e6338(void *a, void *b)
{
    struct { u32 x; void *a; void *b; } s;
    void *r = func_020e33bc(a, b);
    if (r != 0) {
        return r;
    }
    s.a = a;
    s.b = b;
    return func_020b1cfc(0, 0xcc, func_020e34a4, &s);
}
