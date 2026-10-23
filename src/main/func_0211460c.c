#include "types.h"
extern struct { u8 pad[0x28]; u32 f28; u32 f2c; u32 padx[3]; u32 f3c; u32 f40; } data_02132f3c;
extern u8 data_02132eb4[];
extern u8 data_02132f80[];
extern u8 data_02132f84[];
extern void func_02086244(void *, void *);
extern void func_0208610c(u32);
void func_0211460c(void)
{
    func_02086244(data_02132f80, data_02132eb4);
    func_02086244(data_02132f84, data_02132eb4);
    if (data_02132f3c.f3c == 0) return;
    func_0208610c(data_02132f3c.f3c);
    data_02132f3c.f3c = 0;
}
