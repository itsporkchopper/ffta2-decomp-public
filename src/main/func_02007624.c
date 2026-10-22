#include "types.h"

typedef struct { u8 pad[0xb4]; u32 fb4; } T;

void func_02007624(T *t, u32 v)
{
    t->fb4 = v;
}
