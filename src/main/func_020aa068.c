#include "types.h"
extern void func_021025a8(void *, s32, s32);
extern void func_02007b7c(u32, u32);
extern void func_02005640(u32, u32, u32);
extern void func_0208610c(u32);
extern char data_02130e34[];
extern struct { u32 pad[5]; u32 f14; u32 f18; u32 f1c; } data_02130e84;

void func_020aa068(void)
{
    func_021025a8(data_02130e34, 0, 0);
    data_02130e84.f1c = 0;
    func_02007b7c(data_02130e84.f18, data_02130e84.f14);
    func_02005640(data_02130e84.f18, data_02130e84.f1c, data_02130e84.f14);
    func_0208610c(data_02130e84.f18);
    data_02130e84.f18 = 0;
}
