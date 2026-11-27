#include "types.h"
typedef struct { u8 pad[0x2c]; u32 instanceFlags; } ActorInstanceFlagsAccess;
extern void UnitActorManager_SetAnimationLooping(u32, ActorInstanceFlagsAccess *, u32);
extern void UnitActorManager_SetAnimationPaused(u32, ActorInstanceFlagsAccess *, u32);
extern void UnitActor_ForceLayerPalettes(ActorInstanceFlagsAccess *, u32);
extern void UnitActorManager_SetAlternateFrameAnimationStepEnabled(u32, ActorInstanceFlagsAccess *, u32);
extern void UnitActorManager_SetDoubleAnimationStepEnabled(u32, ActorInstanceFlagsAccess *, u32);
extern u32 UnitActor_ArePaletteUpdatesEnabled(ActorInstanceFlagsAccess *);
extern void UnitActor_RefreshPaletteEffectMode(ActorInstanceFlagsAccess *);
extern void UnitActor_RebuildPaletteBuffer(u32, ActorInstanceFlagsAccess *);
void UnitActor_ApplyAnimationControlFlags(u32 manager, ActorInstanceFlagsAccess *actor, u32 controlFlags)
{
    UnitActorManager_SetAnimationLooping(manager, actor, (controlFlags & 4) != 0);
    UnitActorManager_SetAnimationPaused(manager, actor, (controlFlags & 2) != 0);
    UnitActor_ForceLayerPalettes(actor, (controlFlags & 0x40) != 0);
    UnitActorManager_SetAlternateFrameAnimationStepEnabled(manager, actor, (controlFlags & 0x400) != 0);
    UnitActorManager_SetDoubleAnimationStepEnabled(manager, actor, (controlFlags & 0x200) != 0);
    if (controlFlags & 0x800) {
        if (UnitActor_ArePaletteUpdatesEnabled(actor) != 0) {
            UnitActor_RefreshPaletteEffectMode(actor);
            UnitActor_RebuildPaletteBuffer(manager, actor);
        }
    }
    actor->instanceFlags &= ~0xe00000;
    if (controlFlags & 8) actor->instanceFlags |= 0x200000;
    if (controlFlags & 0x10) actor->instanceFlags |= 0x400000;
    if (controlFlags & 0x20) actor->instanceFlags |= 0x800000;
}
