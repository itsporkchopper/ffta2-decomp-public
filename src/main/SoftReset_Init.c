#include "types.h"

extern u8 gSoftResetControl[];
extern void MI_CpuFill8(u8 *p, u32 v, u32 n);
extern void SoftReset_SetInhibit(u32 a);

void SoftReset_Init(void)
{
    MI_CpuFill8(gSoftResetControl, 0, 4);
    SoftReset_SetInhibit(0);
}
