#include "types.h"
extern s32 func_02084af8(u32, u32, u32);
extern s32 func_02084a98(u32);
void func_02067668(u32 *p)
{
    for (;;) {
        while (func_02084af8(5, 0x2f, 1) == 0) {
            ((void (*)(u32))p[3])(1);
        }
        if (func_02084a98(0x2f) == 2) return;
        ((void (*)(u32))p[3])(1);
    }
}
