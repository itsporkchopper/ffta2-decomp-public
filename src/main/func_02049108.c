#include "types.h"
typedef struct { u32 a; u32 b; u16 c; u16 d; } S;
void func_02049108(S *s, u32 b, u16 c)
{
    s->a = 0;
    s->b = b;
    s->c = c;
    s->d = 0;
}
