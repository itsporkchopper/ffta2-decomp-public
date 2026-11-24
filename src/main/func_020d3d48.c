#include "types.h"
extern u8 gMapBackgroundPathFmt[];
extern void OS_SPrintf(void *, void *, u32);
extern void func_0208f87c(void *);
void func_020d3d48(u32 a)
{
    u8 buf[0x40];
    OS_SPrintf(buf, gMapBackgroundPathFmt, a);
    func_0208f87c(buf);
}
