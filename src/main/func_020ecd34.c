#include "types.h"

typedef struct { u16 f0; u16 n; s32 *h4; } S;
extern void func_0203c288(s32 *p);

void func_020ecd34(S *s)
{
    s->h4[2] = -1;
    func_0203c288(s->h4);
    s->h4 = 0;
    s->f0 = 0;
}
