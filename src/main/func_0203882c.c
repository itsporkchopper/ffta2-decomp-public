#include "types.h"

typedef struct { u8 pad[4]; s16 a; u16 b; u32 c; } A;
extern void func_02039214(void *, void *);
extern u32 func_0203761c(void *, s32, u32, u32);

u32 func_0203882c(u8 *p, A *a)
{
    switch (p[1]) {
    case 0:
    case 1:
        func_02039214(p, a);
        return 1;
    case 2:
        return func_0203761c(p, a->a, a->b, a->c);
    default:
        return 1;
    }
}
