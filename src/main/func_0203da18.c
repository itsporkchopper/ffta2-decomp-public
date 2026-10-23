#include "types.h"
typedef struct { u8 pad[0x5fb0]; s32 f5fb0; } C;
extern void func_0204942c(s32 h);
void func_0203da18(C *c)
{
    if (c->f5fb0 == 0) return;
    func_0204942c(c->f5fb0);
}
