#include "types.h"
extern void UnitActor_SetAnimationLooping(void *a, s32 f);
typedef struct { u8 p[0x144]; u32 flags; } B;
typedef struct { u8 p[0x10]; B *animation; } C;
typedef struct { u8 q[0x5a8]; u32 groupActor; u8 r[4]; C **linkedAnimationEntries; } S;
typedef struct { u8 p[0x2000]; S s; } A;

void UnitActorManager_SetAnimationGroupLooping(A *manager, s32 looping)
{
    void *groupActor;
    s32 i;
    groupActor = manager->s.groupActor;
    if (groupActor == 0) return;
    UnitActor_SetAnimationLooping(groupActor, looping);
    i = 0;
    goto cond;
body:
    {
        C *animationEntry = manager->s.linkedAnimationEntries[i];
        if (animationEntry != 0) {
            B *animation = animationEntry->animation;
            if (looping != 0) {
                ((volatile B *)animation)->flags |= 0x400;
                goto next;
            }
            ((volatile B *)animation)->flags &= ~0x400;
        }
    }
next:
    i++;
cond:
    if (i < 5) goto body;
}
