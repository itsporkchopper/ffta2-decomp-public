#include "types.h"
extern void func_02007b7c(u32, u32);
extern void func_0200542c(u32, u32, u32);
extern struct { u32 pad[4]; u32 f10; u32 f14; u32 f18; } data_02130dec;

void func_020aa230(void)
{
    data_02130dec.f18 = 0;
    func_02007b7c(data_02130dec.f14, data_02130dec.f10);
    func_0200542c(data_02130dec.f14, data_02130dec.f18, data_02130dec.f10);
}
