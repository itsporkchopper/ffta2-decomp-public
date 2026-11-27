#include "types.h"
typedef struct { u8 p0[0x14]; u32 f14; u32 f18; u32 f1c; u32 f20; u32 pad24; u32 flags; u8 p2c[6]; u16 f32; u8 p34[2]; u8 queuePhase; u8 p37[6]; u8 f3d; } G;
extern G gEventScriptState;
extern s32 EventScript_GetQueueCount(void);
extern void EventScript_SetNormalSpriteAnimationStepOverride(s32);
void EventScript_RequestQueueStart(void)
{
    if (EventScript_GetQueueCount() == 0) return;
    gEventScriptState.queuePhase = 1;
    EventScript_SetNormalSpriteAnimationStepOverride(1);
}
