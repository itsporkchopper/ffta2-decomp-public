#include "types.h"
typedef struct { u8 pad[0x5fac]; s32 f5fac; } C;
extern void func_0204942c(s32 h);
void func_0203d9dc(C *c)
{
    if (c->f5fac == 0) return;
    func_0204942c(c->f5fac);
}
