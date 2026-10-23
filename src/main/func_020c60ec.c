#include "types.h"

typedef struct { u8 pad[0x74]; s32 n; } C;

void func_020c60ec(C *c)
{
    c->n++;
}
