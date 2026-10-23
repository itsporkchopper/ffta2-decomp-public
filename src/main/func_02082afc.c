#include "types.h"
extern void func_020da6a4(u32, u32, u32, u32);
typedef struct { u32 a, b, c; } S;
void func_02082afc(u8 *self)
{
    S *s = *(S **)(self + 8);
    func_020da6a4(s->b, 0, s->a, 1);
    s->c = 1;
}
