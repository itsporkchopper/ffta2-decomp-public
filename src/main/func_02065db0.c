#include "types.h"
extern BOOL func_02065ea8(u32);
extern BOOL func_02065d94(u32);
extern BOOL func_02065fb4(u32);
extern u8 *func_020b4e18(u32, u32);
void func_02065db0(u32 a, u8 b)
{
    if (func_02065ea8(a)) return;
    if (func_02065d94(a)) return;
    if (func_02065fb4(a)) return;
    func_020b4e18(a, 1)[10] = b;
}
