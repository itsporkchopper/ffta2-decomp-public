#include "types.h"

typedef struct N { struct N *next; } N;
extern void func_0203fd2c(void *a, void *b, s32 c);

void func_0204000c(u8 *a, s32 c)
{
    N *n = *(N **)(a + 0x150);
    goto cond;
body:
    func_0203fd2c(a, n, c);
    n = n->next;
cond:
    if (n != 0) goto body;
}
