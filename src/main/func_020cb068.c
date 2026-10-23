#include "types.h"
typedef struct { u8 b[52]; } E;
extern E *func_020caed0(s32 n);
E *func_020cb068(s32 i)
{
    E *t = func_020caed0(4);
    if (t == 0) return 0;
    if (i < 0) i = 0;
    else if (i > 0x335) i = 0x335;
    return &t[i];
}
