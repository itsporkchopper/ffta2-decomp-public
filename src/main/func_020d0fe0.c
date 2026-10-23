#include "types.h"
typedef struct { u32 k; u32 p[4]; } E;
E *func_020d0fe0(u8 *a, u32 key)
{
    E *t = (E *)(a + 0x21c);
    u8 i = 0;
    E *p;
    u32 k;
    goto cond;
body:
    p = &t[i];
    if (p->k == key) return p;
    i++;
cond:
    if (i < 0x12) goto body;
    return 0;
}
