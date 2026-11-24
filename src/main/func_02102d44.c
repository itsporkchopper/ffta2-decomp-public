#include "types.h"
extern u8 data_02131d04[];
extern void DC_FlushRange(void *p, u32 n);
extern void GXS_LoadOAM(void *p, u32 v, u32 n);
void func_02102d44(void)
{
    DC_FlushRange(data_02131d04, 0x400);
    GXS_LoadOAM(data_02131d04, 0, 0x400);
}
