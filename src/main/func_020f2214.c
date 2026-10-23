#include "types.h"
typedef struct { u8 lo : 4; u8 f : 3; } F;
s32 func_020f2214(F *p)
{
    return p->f != 0;
}
