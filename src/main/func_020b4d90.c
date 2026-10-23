#include "types.h"

typedef struct S {
    void *f0;
    u32 f4;
    u8 f8;
    u8 f9;
    u8 fa;
} S;

void func_020b4d90(S *s)
{
    if (s == 0) {
        return;
    }
    s->f9 = 1;
    if (s->fa == 0) {
        s->f8 = 0;
    }
}
