#include "types.h"
extern void PushCommand_impl(u32, u32, u32, u32, u32);
extern u32 func_0200a578(u32, u32, u32);
void func_02009bb0(u32 a, u32 b, u32 c, u32 d, u32 e) {
    u32 r = func_0200a578(a, d, e);
    PushCommand_impl(0x12, a, b, c, r);
}
