#include "types.h"
typedef struct { u16 a, b, c; } P;
extern P *func_020d4b58(u32 k);
BOOL func_020d6150(u32 k, u16 c)
{
    P *p = func_020d4b58(k);
    if (p == 0) {
        return 0;
    }
    p->c = c;
    return 1;
}
