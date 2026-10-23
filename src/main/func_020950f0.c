#include "types.h"
typedef struct { u8 a, b, c, d; } E;
s32 func_020950f0(E *e)
{
    s32 i = 0;
    goto cond;
body:
    if (e[i].b == 0xff) return i;
    i++;
cond:
    if (i < 0x10) goto body;
    return -1;
}
