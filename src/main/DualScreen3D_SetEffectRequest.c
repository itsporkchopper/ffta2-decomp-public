#include "types.h"
extern u8 gDualScreen3DSequenceRequestState[];
extern void MI_CpuFill8(void *, u32, u32);
void DualScreen3D_SetEffectRequest(u32 *a)
{
    MI_CpuFill8(gDualScreen3DSequenceRequestState, 0, 0x18);
    ((u32 *)gDualScreen3DSequenceRequestState)[2] = a[1];
    ((u32 *)gDualScreen3DSequenceRequestState)[3] = a[2];
    ((u32 *)gDualScreen3DSequenceRequestState)[4] = a[4];
    ((u32 *)gDualScreen3DSequenceRequestState)[5] = a[5];
}
