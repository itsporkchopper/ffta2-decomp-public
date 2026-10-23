#include "types.h"
extern struct { u8 p[0x48]; u8 f48; u8 f49; } data_02131bec;
void func_020f9b34(u32 a, u32 b)
{
    if (a > 0x10) a = 0x10;
    if (b > 0x10) b = 0x10;
    data_02131bec.f48 = a;
    data_02131bec.f49 = b;
}
