#include "types.h"

typedef struct {
    u8 pad[8];
    u32 lo : 24;
    u32 g : 2;
} O;

void func_020b048c(O *o, u32 v)
{
    o->g = v;
}
