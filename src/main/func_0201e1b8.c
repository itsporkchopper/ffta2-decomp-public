#include "types.h"

extern s32 data_02125fd0;
extern s8 data_02126194;
extern u32 OS_DisableInterrupts(void);
extern void OS_RestoreInterrupts(u32 s);
extern void func_0201f670(u32 a);
extern void AudioStream_WakeThread(void);

void func_0201e1b8(void)
{
    u32 s = OS_DisableInterrupts();
    data_02125fd0++;
    if (data_02126194 == 1) {
        data_02126194 = 2;
        func_0201f670(2);
    } else {
        OS_RestoreInterrupts(s);
        AudioStream_WakeThread();
    }
}
