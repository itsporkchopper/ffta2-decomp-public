#include "types.h"
typedef struct { u8 b[28]; } E;
extern E *func_020caed0(s32 n);
E *func_020caff0(s32 i)
{
    E *t = func_020caed0(0);
    if (t == 0) return 0;
    if (i < 0) i = 0;
    else if (i > 0x71) i = 0x71;
    return &t[i];
}
