#include "types.h"
extern u8 gResourceHeaps[];
extern u8 data_02132eb4[];
extern u32 data_02132f4c[];
extern void func_02086284(void *, void *);
void func_021143b8(u32 a)
{
    u32 off = a * 0x14;
    func_02086284(gResourceHeaps + off, data_02132eb4);
    *(u32 *)((u8 *)data_02132f4c + off) = a;
}
