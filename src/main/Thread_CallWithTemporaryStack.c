#include "types.h"

extern s32 Thread_CallOnStackWithArgumentArray(void *fn, u8 *sp, u32 *args);

s32 Thread_CallWithTemporaryStack(void *callback, u32 *base, u32 size, u32 a, u32 b, u32 c, u32 off)
{
    u32 args[4];
    u8 *sp;
    *base = 0x12345678;
    sp = (u8 *)base + size;
    args[0] = a;
    args[1] = b;
    args[2] = c;
    args[3] = off;
    return Thread_CallOnStackWithArgumentArray(callback, sp, args);
}
