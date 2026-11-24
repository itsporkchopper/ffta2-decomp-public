#include "types.h"

extern u8 gUiResourceBatchPool[];
extern void MI_CpuFill8(void *p, s32 v, s32 n);

void UiResourceBatch_InitPool(void)
{
    MI_CpuFill8(gUiResourceBatchPool, 0, 0x30);
}
