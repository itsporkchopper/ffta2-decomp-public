#include "types.h"
#pragma opt_propagation off
extern s32 func_02084af8(u32, u32, u32);
extern s32 func_02084a98(u32);
void func_02067668(u32 *p)
{
    u32 one = 1;
    u32 c = one;
    u32 b = 0x2f;
    u32 a = 5;
    for (;;) {
        while (func_02084af8(a, b, c) == 0) {
            ((void (*)(u32))p[3])(one);
        }
        c = one;
        b = 0x2f;
        if (func_02084a98(b) == 2) return;
        ((void (*)(u32))p[3])(c);
    }
}
