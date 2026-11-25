#include "types.h"

typedef struct { u8 pad[0x144]; u32 f144; } SpriteAnimationAccess;
typedef struct { u8 pad[0x10]; SpriteAnimationAccess *animation; } AnimationCacheEntryAccess;
typedef struct ActorAccess { u8 pad[0x74]; AnimationCacheEntryAccess *f74; } ActorAccess;
typedef struct { u8 pad[0x2000]; u8 pad2[0x5a8]; ActorAccess *projectionActor; u8 pad3[4]; AnimationCacheEntryAccess **projectionAnimationEntries; } ActorProjectionManagerAccess;

extern void UnitActor_SetAnimationFrame(ActorAccess *, u32);
extern void SpriteAnim_SetFrame(SpriteAnimationAccess *, u32);

#pragma opt_common_subs off
void UnitActorManager_SetGroupAnimationFrame(ActorProjectionManagerAccess *manager, u32 frame)
{
    u32 frame16;
    s32 i;
    if (manager->projectionActor == 0) return;
    UnitActor_SetAnimationFrame(manager->projectionActor, (u16)frame);
    frame16 = frame << 16;
    i = 0;
    frame16 >>= 16;
    goto cond;
body:
    if (manager->projectionAnimationEntries[i] != 0) {
        SpriteAnim_SetFrame(manager->projectionAnimationEntries[i]->animation, frame16);
    }
    i++;
cond:
    if (i < 5) goto body;
}
