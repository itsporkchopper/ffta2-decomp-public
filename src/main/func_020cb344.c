#include "types.h"
typedef struct { u8 b[16]; } E;
extern E *func_020caed0(s32 n);
E *func_020cb344(s32 i)
{
    E *t = func_020caed0(14);
    if (t == 0) return 0;
    if (i < 0) i = 0;
    else if (i > 0x7f) i = 0x7f;
    return &t[i];
}
