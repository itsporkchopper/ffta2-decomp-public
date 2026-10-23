#include "types.h"

typedef struct {
    u8 pad[0x1c];
    u32 pad0 : 4;
    u32 v : 8;
    u32 rest : 20;
} S;

void func_020b18c4(S *s, u8 v)
{
    s->v = v;
}
