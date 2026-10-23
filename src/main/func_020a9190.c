#include "types.h"
extern struct { u32 pad0; u32 f4; } data_02130174;
extern void func_020835a4(s32, s32, u32, s32);
void func_020a9190(void)
{
    if (data_02130174.f4 == 0) return;
    func_020835a4(0x19, 0x59e, data_02130174.f4, 2);
    func_020835a4(0x19, 0x5a0, data_02130174.f4, 2);
}
