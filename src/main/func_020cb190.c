#include "types.h"
typedef struct { u8 b[12]; } E;
extern E *func_020caed0(s32 n);
E *func_020cb190(s32 i)
{
    E *t = func_020caed0(3);
    if (t == 0) return 0;
    if (i < 0) i = 0;
    else if (i > 0x2d1) i = 0x2d1;
    return &t[i];
}
