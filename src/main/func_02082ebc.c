#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
extern void func_02024948(u32, u32);
void func_02082ebc(u32 a, u32 b)
{
    func_02024948(a, (u8)Unit_GetProperty(b, 2));
}
