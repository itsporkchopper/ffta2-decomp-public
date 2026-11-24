#include "types.h"
typedef struct { u8 pad[0x12]; u16 f12; } S;
extern S *Unit_GetProperty(u32 a, u32 b);
void func_02066b14(u32 a)
{
    Unit_GetProperty(a, 1)->f12 = 0x64;
}
