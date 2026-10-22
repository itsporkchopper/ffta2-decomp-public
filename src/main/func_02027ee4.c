#include "types.h"

typedef struct G { u32 pad[2]; u32 f8; } G;
typedef struct O { u32 pad[3]; void (*fn)(u32); } O;
extern G data_021289cc;
extern void func_02090ed0(u32 a);

void func_02027ee4(O *o)
{
    data_021289cc.f8 = 1;
    o->fn(0x3c);
    func_02090ed0(0);
}
