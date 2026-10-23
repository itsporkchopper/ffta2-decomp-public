#include "types.h"
extern void func_02007b7c(u32, u32);
extern void func_0200542c(u32, u32, u32);
extern void func_0208610c(u32);
extern struct { u32 pad[4]; u32 f10; u32 f14; u32 f18; } data_02130dc8;

void func_020aa268(void)
{
    data_02130dc8.f18 = 0;
    func_02007b7c(data_02130dc8.f14, data_02130dc8.f10);
    func_0200542c(data_02130dc8.f14, data_02130dc8.f18, data_02130dc8.f10);
    func_0208610c(data_02130dc8.f14);
    data_02130dc8.f14 = 0;
}
