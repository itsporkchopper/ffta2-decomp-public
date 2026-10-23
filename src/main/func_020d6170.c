#include "types.h"
typedef struct { u32 a, b, c; } P;
extern P *func_020d4b58(u32 k);
void func_020d6170(u32 k, u32 c)
{
    P *p = func_020d4b58(k);
    if (p != 0) {
        p->c = c;
    }
}
