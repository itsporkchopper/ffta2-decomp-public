#include "types.h"

typedef struct { u8 pad[4]; u16 h4; } T;
extern T *func_020b4e18(void *, s32);
extern void func_020d0c20(u32, s32);

void func_020984a8(void *a)
{
    T *t = func_020b4e18(a, 1);
    if (t == 0 || t->h4 == 0) return;
    func_020d0c20(t->h4, 1);
    t->h4 = 0;
}
