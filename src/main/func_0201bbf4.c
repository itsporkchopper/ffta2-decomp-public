#include "types.h"
typedef struct S { u8 pad[0x44]; u32 f44; u32 f48; } S;
extern void func_0201b304(u32 a);
void func_0201bbf4(S *s)
{
    if (s->f44 == 0) return;
    func_0201b304(s->f44);
    s->f44 = 0;
    s->f48 = 0;
}
