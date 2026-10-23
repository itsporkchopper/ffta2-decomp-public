#include "types.h"
extern u8 data_0211db78[];
extern void func_02006be8(void *, void *, u32);
extern void func_0208f87c(void *);
void func_020d3d48(u32 a)
{
    u8 buf[0x40];
    func_02006be8(buf, data_0211db78, a);
    func_0208f87c(buf);
}
