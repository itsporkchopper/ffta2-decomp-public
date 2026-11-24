#include "types.h"
extern u32 SaveData_GetByteVariable(u32 a);
extern void func_020976e0(s32 a, u32 b, u32 c, u32 d, u32 e);
void func_021139d0(s32 a, s32 b)
{
    u32 w = (a >> 8) & 0xff;
    u32 x = a & 0xff;
    u32 y = (b >> 8) & 0xff;
    u32 z = b & 0xff;
    if (w >= 0xc4) w = SaveData_GetByteVariable(w);
    if (x >= 0xc4) x = SaveData_GetByteVariable(x);
    if (y >= 0xc4) y = SaveData_GetByteVariable(y);
    if (z >= 0xc4) z = SaveData_GetByteVariable(z);
    func_020976e0(0, w, x, y, z);
}
