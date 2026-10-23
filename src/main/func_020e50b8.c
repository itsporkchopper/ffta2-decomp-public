#include "types.h"

typedef struct O {
    u32 pad[0x20];
    u32 f80_0 : 1;
    u32 rest : 31;
    u8 f84;
} O;

extern void func_020b1fdc(O *o);

void func_020e50b8(O *o)
{
    if (o == 0) return;
    if (o->f84 == 1) {
        func_020b1fdc(o);
        return;
    }
    o->f80_0 = 1;
}
