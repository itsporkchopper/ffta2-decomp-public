#include "types.h"

extern void func_02030454(void *p);

typedef struct { u8 *first; u32 b; } G;
extern G *data_02128b60;

void func_0202906c(void)
{
    u8 *p = data_02128b60->first;
    u8 *next;
    goto cond;
body:
    next = *(u8 **)(p + 0xe8);
    func_02030454(p);
    p = next;
cond:
    if (p != 0) goto body;
    data_02128b60->first = 0;
    data_02128b60->b = 0;
}
