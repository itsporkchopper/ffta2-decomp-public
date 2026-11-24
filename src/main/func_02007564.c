#include "types.h"

typedef struct { u8 pad[0xb0]; u32 fb0; } T;

extern void OS_WakeupThreadDirect(T *);

void func_02007564(T **pp)
{
    T *t = *pp;

    *pp = 0;
    t->fb0 = 0;
    OS_WakeupThreadDirect(t);
}
