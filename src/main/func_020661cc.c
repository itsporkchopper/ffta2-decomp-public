#include "types.h"
typedef struct N { struct N *next; } N;
extern void func_02066168(u8 *, N *);
void func_020661cc(u8 *a)
{
    N *p = *(N **)(a + 0x70);
    goto cond;
body:
    func_02066168(a, p);
    p = p->next;
cond:
    if (p != 0) goto body;
}
