#include "types.h"

typedef struct { u32 w0; u16 id; } S;
extern u32 func_02008b58(void);
extern u32 func_02008b2c(void);
extern void func_02008b6c(u32);
extern void func_02008b40(u32);

s32 func_0200695c(u32 a, S *s, void (*cb)(void), u32 mode)
{
    u32 old;
    if (a != s->id) {
        return -2;
    }
    if (mode != 0) {
        old = func_02008b58();
    } else {
        old = func_02008b2c();
    }
    s->id = 0;
    if (cb != 0) {
        cb();
    }
    s->w0 = 0;
    if (mode != 0) {
        func_02008b6c(old);
    } else {
        func_02008b40(old);
    }
    return 0;
}
