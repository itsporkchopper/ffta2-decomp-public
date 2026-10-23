#include "types.h"
typedef struct { u8 b[8]; } E;
extern E *func_020caed0(s32 n);
E *func_020cb248(s32 i)
{
    E *t = func_020caed0(10);
    if (t == 0) return 0;
    if (i < 0) i = 0;
    else if (i > 0x1ff) i = 0x1ff;
    return &t[i];
}
