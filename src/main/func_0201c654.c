#include "types.h"
typedef struct S { u32 f0; u8 f4[1]; } S;
extern void NNS_FndInitList(void *l, u32 n);
extern u32 func_0201c688(S *s);
BOOL func_0201c654(S *s, u32 v)
{
    NNS_FndInitList(s->f4, 0xc);
    s->f0 = v;
    return func_0201c688(s) != 0;
}
