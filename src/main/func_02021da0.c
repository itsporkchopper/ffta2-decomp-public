#include "types.h"

extern void Mem_FreeAny(void *);

void func_02021da0(void **o)
{
    void *p;

    if (o != 0 && (p = *o) != 0) {
        Mem_FreeAny(p);
        *o = 0;
    }
}
