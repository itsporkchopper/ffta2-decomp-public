#include "types.h"

extern void func_0205ec60(void *n, u32 x);

typedef struct N {
    struct N *next;
} N;

void func_0205ec30(u8 *o, u32 x)
{
    N *n = *(N **)(o + 0x25a0);
    goto cond;
body:
    func_0205ec60(n, x);
    n = n->next;
cond:
    if (n != 0) goto body;
}
