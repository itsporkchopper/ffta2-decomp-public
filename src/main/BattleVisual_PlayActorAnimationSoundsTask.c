#pragma opt_lifetimes off
#include "item_data.h"

typedef struct { u32 unitActor; u16 itemId; } ActorAnimationSoundsParams;
typedef struct { u8 pad0[8]; ActorAnimationSoundsParams *params; void (*wait)(u32 n); } ActorAnimationSoundsTaskView;
typedef struct { u8 pad0[0xc]; void (*wait)(u32 n); } TaskYieldPrefixView;

extern s32 UnitActor_CollectFirstLayerAnimationEvents(void *buf, u32 actor);
extern s32 Array_ContainsS16(s16 *p, s32 n, s32 searchValue);
extern void Sound_PlayBattleEffect(u32 soundId);

void BattleVisual_PlayActorAnimationSoundsTask(ActorAnimationSoundsTaskView *task)
{
    u8 animationEvents[0x20];
    u8 *animationEventBuffer;
    s32 animationEventCount;
    u32 event0x0bSoundPlayed;
    u32 event0x10SoundPlayed;
    u32 event0x0bSoundId;
    ActorAnimationSoundsParams *params;
    u32 unitActor;
    ActorAnimationSoundsTaskView *taskView;
    event0x0bSoundPlayed = 0;
    event0x10SoundPlayed = event0x0bSoundPlayed;
    taskView = task;
    params = taskView->params;
    unitActor = params->unitActor;
    switch (ItemData_GetRecord(params->itemId)->type) {
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10:
        event0x0bSoundId = 0x47;
        break;
    case 17: case 19: case 20:
        event0x0bSoundId = 0x4c;
        break;
    default:
        event0x0bSoundId = 0x57;
        break;
    }
    animationEventBuffer = (u8 *)animationEvents;
    for (;;) {
        animationEventCount = UnitActor_CollectFirstLayerAnimationEvents(animationEventBuffer, unitActor);
        if (event0x0bSoundPlayed == 0) {
            if (Array_ContainsS16((s16 *)animationEventBuffer, animationEventCount, 0xb) != 0) {
                event0x0bSoundPlayed = 1;
                Sound_PlayBattleEffect(event0x0bSoundId);
            }
        }
        if (event0x10SoundPlayed == 0) {
            if (Array_ContainsS16((s16 *)animationEventBuffer, animationEventCount, 0x10) != 0) {
                Sound_PlayBattleEffect(0x57);
                event0x10SoundPlayed = 1;
            }
        }
        ((TaskYieldPrefixView *)taskView)->wait(1);
    }
}
