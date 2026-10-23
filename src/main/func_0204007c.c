#include "types.h"

extern void func_0204000c(void *a, s32 b);

s32 func_0204007c(void *a, void (*f)(void *, s32), s32 c)
{
    if (f == 0) {
        func_0204000c(a, c);
    } else {
        f(a, c);
    }
    return 1;
}
