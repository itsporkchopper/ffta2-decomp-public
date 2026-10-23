#include "types.h"
extern u32 data_02131444;
extern u8 data_0211d504[];
extern u32 func_020a3f8c(u8 *a, s32 b, s32 c);
extern void func_020cad6c(s32 a, s32 b);
void func_020caefc(void)
{
    data_02131444 = func_020a3f8c(data_0211d504, 7, 0);
    func_020cad6c(0, -1);
    func_020cad6c(1, -1);
    func_020cad6c(0x10, -1);
    func_020cad6c(0x11, -1);
    func_020cad6c(0x12, -1);
    func_020cad6c(4, -1);
    func_020cad6c(6, -1);
    func_020cad6c(7, -1);
    func_020cad6c(0x24, -1);
    func_020cad6c(0x18, -1);
    func_020cad6c(0x13, -1);
    func_020cad6c(0x20, -1);
}
