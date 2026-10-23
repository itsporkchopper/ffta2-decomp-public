#include "types.h"
extern struct { u32 f0; u32 f4; u32 f8; } data_02132ea8;
extern void func_02009594(void *, s32, s32);
extern void func_0208610c(u32);
void func_02114698(void)
{
    if (data_02132ea8.f0 != 0) func_0208610c(data_02132ea8.f0);
    func_02009594(&data_02132ea8, 0, 0xc);
}
