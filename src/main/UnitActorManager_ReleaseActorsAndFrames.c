#include "types.h"
typedef struct { s32 pad[2]; s32 f8; } T;
typedef struct { u8 pad[0x25a0]; u32 activeActorHead; u32 spriteAnimManager; u8 pad2[0x269c - 0x25a8]; T *splashFrameSet; u32 f6a0; T *shadowFrameSet; T *xlShadowFrameSet; } A;
extern void SpriteFrame_FreeRuntime(T *frameSet);
extern void UnitActor_Release(A *actorManager, u32 actor);
u32 UnitActorManager_ReleaseActorsAndFrames(A *manager)
{
    if (manager->shadowFrameSet != 0) {
        manager->shadowFrameSet->f8 = -1;
        SpriteFrame_FreeRuntime(manager->shadowFrameSet);
    }
    if (manager->xlShadowFrameSet != 0) {
        manager->xlShadowFrameSet->f8 = -1;
        SpriteFrame_FreeRuntime(manager->xlShadowFrameSet);
    }
    SpriteFrame_FreeRuntime(manager->splashFrameSet);
w:
    if (manager->activeActorHead != 0) {
        UnitActor_Release(manager, manager->activeActorHead);
        goto w;
    }
    return manager->spriteAnimManager;
}
