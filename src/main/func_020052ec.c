#include "types.h"

void func_020052ec(s32 a, s32 b)
{
    vu32 *r = (vu32 *)0x4000468;
    *r = b;
    *r = a;
    *r = 0;
    *r = -a;
    *r = b;
    *r = 0;
    *r = 0;
    *r = 0;
    *r = 0x1000;
}
