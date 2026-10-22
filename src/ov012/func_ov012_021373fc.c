#include "types.h"

extern u32 data_ov012_021375c8;
extern void func_020b1cfc(u32, u32, void *, void *);
extern void func_ov012_02136e48(void);

void func_ov012_021373fc(u32 a)
{
    u32 args[3];
    if (data_ov012_021375c8 != 0) return;
    args[1] = a;
    func_020b1cfc(0, 0x204, func_ov012_02136e48, args);
}
