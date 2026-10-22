#include "types.h"

typedef struct {
    u8 pad[0x86];
    u8 f86;
} O;

extern void func_ov012_0213633c(O *, u32);

void func_ov012_0213669c(O *o, s32 msg, u32 v)
{
    if (msg != 0x10000005) return;
    if (v == o->f86) return;
    func_ov012_0213633c(o, (u8)v);
}
