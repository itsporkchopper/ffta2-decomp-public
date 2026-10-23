#include "types.h"
typedef struct { u8 pad[0x12]; u16 f12; } S;
extern S *func_020b4e18(u32 a, u32 b);
void func_02066b14(u32 a)
{
    func_020b4e18(a, 1)->f12 = 0x64;
}
