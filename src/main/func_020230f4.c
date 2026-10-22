#include "types.h"

extern struct { u32 p0; void *p4; } data_02127cfc;
extern u8 data_02127cf8[];
extern void func_02022494(void *);
extern void func_02021458(u8 *);

void func_020230f4(void)
{
    func_02022494(data_02127cfc.p4);
    func_02021458(data_02127cf8 + 4);
}
