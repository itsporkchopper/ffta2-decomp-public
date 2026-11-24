#include "types.h"

extern void MI_CpuFill8(void *p, u32 v, u32 n);

void EfxAudio_ClearArchiveRecord(void *p)
{
    MI_CpuFill8(p, 0, 0x48);
}
