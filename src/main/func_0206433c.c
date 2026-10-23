#include "types.h"
typedef struct { u8 pad[0x10]; u8 b10; u8 p; u16 h12; } T;
extern T *func_02064358(u32, u32);
void func_0206433c(u32 a, u32 b)
{
    T *t = func_02064358(a, b);
    t->h12 = 1;
    t->b10 = 0xe;
}
