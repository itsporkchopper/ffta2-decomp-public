#include "types.h"
extern char data_0211d19c[];
extern void func_02006be8(void *buf, void *fmt, u32 n);
extern u32 func_020a48b0(u32 p);
extern void func_020a370c(void *p);
void func_020a4990(u32 p)
{
    u8 buf[0x10];
    u32 r = func_020a48b0(p);
    func_02006be8(buf, data_0211d19c, r);
    func_020a370c(buf);
}
