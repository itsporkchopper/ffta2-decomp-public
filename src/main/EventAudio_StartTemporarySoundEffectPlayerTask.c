#include "types.h"
typedef struct { u32 f0, f4, f8; } G;
extern G data_02131b50;
extern u32 Task_Create(u32, void *, u32, u32);
extern void EventAudio_RunTemporarySoundEffectPlayerTask(void);
void EventAudio_StartTemporarySoundEffectPlayerTask(void)
{
    data_02131b50.f4 = 0;
    data_02131b50.f8 = Task_Create(5, EventAudio_RunTemporarySoundEffectPlayerTask, 0x2000, 0xa9);
}
