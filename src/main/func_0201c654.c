#include "types.h"
typedef struct S { u32 f0; u8 f4[1]; } S;
extern void func_0201a6b8(void *l, u32 n);
extern u32 func_0201c688(S *s);
BOOL func_0201c654(S *s, u32 v)
{
    func_0201a6b8(s->f4, 0xc);
    s->f0 = v;
    return func_0201c688(s) != 0;
}
