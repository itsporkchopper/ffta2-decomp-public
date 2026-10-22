#include "types.h"

typedef struct {
    u32 pad[7];
    u32 f1c;
} S;

void func_02020068(S *s, u32 v)
{
    s->f1c = v;
}
