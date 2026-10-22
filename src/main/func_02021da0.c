#include "types.h"

extern void func_02030454(void *);

void func_02021da0(void **o)
{
    void *p;

    if (o != 0 && (p = *o) != 0) {
        func_02030454(p);
        *o = 0;
    }
}
