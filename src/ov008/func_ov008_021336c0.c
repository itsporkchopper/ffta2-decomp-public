#include "types.h"

typedef struct { u8 pad[0x84]; u8 f : 1; } S;

void func_ov008_021336c0(S *s)
{
    s->f = 1;
}
