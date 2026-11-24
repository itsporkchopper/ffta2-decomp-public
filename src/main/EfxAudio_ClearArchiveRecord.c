#include "types.h"

extern void MI_CpuFill8(void *p, u32 v, u32 n);

void EfxAudio_ClearArchiveRecord(void *record)
{
    MI_CpuFill8(record, 0, 0x48);
}
