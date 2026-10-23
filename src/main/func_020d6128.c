#include "types.h"
typedef struct { u16 a, b; } P;
extern P *func_020d4b58(u32 k);
BOOL func_020d6128(u32 k, u16 a, u16 b)
{
    P *p = func_020d4b58(k);
    if (p == 0) {
        return 0;
    }
    p->a = a;
    p->b = b;
    return 1;
}
