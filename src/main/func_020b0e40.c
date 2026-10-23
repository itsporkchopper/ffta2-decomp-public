#include "types.h"

typedef struct {
    u8 pad[0x1b];
    u8 b1b;
} O;

void func_020b0e40(O *o)
{
    o->b1b = 0;
}
