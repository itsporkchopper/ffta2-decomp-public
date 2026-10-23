#include "types.h"
typedef struct { u8 p[0xc]; void (*f)(u32); } S;
extern s32 func_02020000(u32 a);
void func_0204905c(u32 a, S *s)
{
    for (;;) {
        if (func_02020000(a) != 0) return;
        s->f(1);
    }
}
