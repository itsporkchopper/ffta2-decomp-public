#include "types.h"

extern void EfxAudio_ReleaseAllArchivesTask(void *o);
extern void Task_Create(u32 a, void *f, u32 c, u32 d);

void EfxAudio_RequestArchiveReleaseAll(void)
{
    Task_Create(3, EfxAudio_ReleaseAllArchivesTask, 0x400, 0xad);
}
