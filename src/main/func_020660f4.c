#include "types.h"
typedef struct N { struct N *next; } N;
extern void func_0206411c(u8 *, N *, u32, u32);
void func_020660f4(u8 *a, u32 b, u32 c)
{
    N *p = *(N **)(a + 0x25a0);
    goto cond;
body:
    func_0206411c(a, p, b, c);
    p = p->next;
cond:
    if (p != 0) goto body;
}
