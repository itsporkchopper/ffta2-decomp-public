#include "types.h"

typedef struct {
    u8 pad[0x80];
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
    u32 f4 : 1;
    u32 f5 : 1;
    u8 pad2[0x3fc - 0x84];
    void *p3fc;
} O;

extern void func_0210bd98(void *p);

void func_0210cbe8(O *o, s32 a)
{
    if (o == 0) return;
    if (a == 0) o->f5 = 1; else o->f5 = 0;
    func_0210bd98(o->p3fc);
}
