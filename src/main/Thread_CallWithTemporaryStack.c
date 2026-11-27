#include "types.h"

extern void Thread_CallOnStackWithArgumentArray(void *fn, u8 *sp, u32 *args);

void Thread_CallWithTemporaryStack(void *fn, u32 *base, u32 size, u32 a, u32 b, u32 c, u32 d)
{
    u32 args[4];
    u8 *sp;
    *base = 0x12345678;
    sp = (u8 *)base + size;
    args[0] = a;
    args[1] = b;
    args[2] = c;
    args[3] = d;
    Thread_CallOnStackWithArgumentArray(fn, sp, args);
}
