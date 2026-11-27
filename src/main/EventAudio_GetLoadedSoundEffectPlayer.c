#include "types.h"
typedef struct { u32 f0, f4, f8; } G;
extern G gBattleVisualUnitPresentationTask;
u32 EventAudio_GetLoadedSoundEffectPlayer(void)
{
    return gBattleVisualUnitPresentationTask.f4;
}
