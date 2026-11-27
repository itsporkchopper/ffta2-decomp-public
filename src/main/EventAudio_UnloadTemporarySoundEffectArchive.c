#include "types.h"
typedef struct { u32 f0, f4, f8; } G;
extern G gBattleVisualUnitPresentationTask;
extern void SndPlayer_UnloadArchive(u32);
void EventAudio_UnloadTemporarySoundEffectArchive(void)
{
    if (gBattleVisualUnitPresentationTask.f4 != 0) SndPlayer_UnloadArchive(gBattleVisualUnitPresentationTask.f4);
    gBattleVisualUnitPresentationTask.f4 = 0;
}
