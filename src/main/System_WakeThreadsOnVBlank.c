#include "types.h"

extern s32 gCallbackQueueVBlankCount;
extern s8 data_02126194;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 s);
extern void FileEntry_WakeReadThread(u32 a);
extern void AudioStream_WakeThread(void);

void System_WakeThreadsOnVBlank(void)
{
    u32 s = OS_DisableInterrupts();
    gCallbackQueueVBlankCount++;
    if (data_02126194 == 1) {
        data_02126194 = 2;
        FileEntry_WakeReadThread(2);
    } else {
        OS_RestoreInterrupts(s);
        AudioStream_WakeThread();
    }
}
