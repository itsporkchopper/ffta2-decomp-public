#include "types.h"
typedef struct { u32 f0, f4, f8; } G;
extern G gBattleVisualUnitPresentationTask;
BOOL EventAudio_IsTemporarySoundEffectPlayerTaskIdle(void)
{
    return gBattleVisualUnitPresentationTask.f8 == 0;
}
