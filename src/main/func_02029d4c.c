#include "types.h"
typedef struct { u8 pad[0x40]; u16 f40; u8 pad2[2]; s32 f44; u8 f48_0 : 1; } S;
void func_02029d4c(S *s, u16 v)
{
    s->f44 = -1;
    s->f40 = v;
    s->f48_0 = 0;
}
