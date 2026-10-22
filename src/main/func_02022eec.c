#include "types.h"

extern struct { u32 p0; u32 p4; u32 p8; void *pc; } data_02127cfc;
extern u8 data_02127d04[];
extern void func_02022494(void *);
extern void func_02021458(u8 *);

void func_02022eec(void)
{
    func_02022494(data_02127cfc.pc);
    func_02021458(data_02127d04);
}
