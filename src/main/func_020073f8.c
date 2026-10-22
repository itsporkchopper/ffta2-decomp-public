#include "types.h"

typedef struct { u8 pad[0x90]; u8 *stk; u32 pad94; u32 f98; } T;

void func_020073f8(T *t, u32 v)
{
    t->f98 = v;
    if (v != 0) {
        *(u32 *)(t->stk + v) = 0x597dfbd9;
    }
}
