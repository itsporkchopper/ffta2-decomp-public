#include "types.h"

typedef struct { u8 pad[0x144]; u32 f144; } I;
typedef struct { u8 pad[0x10]; I *animation; } N;
typedef struct O { u8 pad[0x74]; N *f74; } O;
typedef struct { u8 pad[0x2000]; u8 pad2[0x5a8]; O *groupActor; u8 pad3[4]; N **linkedAnimationEntries; } W;

extern void UnitActor_SetAnimationPaused(O *, u32);
extern void SpriteAnim_SetPaused(I *, u32);

void UnitActorManager_SetAnimationGroupPaused(W *manager, u32 paused)
{
    s32 i;
    if (manager->groupActor == 0) return;
    UnitActor_SetAnimationPaused(manager->groupActor, paused);
    i = 0;
    goto cond;
body:
    if (manager->linkedAnimationEntries[i] != 0) {
        SpriteAnim_SetPaused(manager->linkedAnimationEntries[i]->animation, paused);
    }
    i++;
cond:
    if (i < 5) goto body;
}
