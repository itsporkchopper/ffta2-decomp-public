#include "types.h"
extern struct { u8 p[0x44]; u32 f44; } data_02131bec;
void func_020f9ad8(u32 a)
{
    data_02131bec.f44 = a;
}
