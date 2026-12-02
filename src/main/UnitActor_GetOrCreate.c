#include "types.h"
#include "unit_actor.h"
extern u32 UnitActor_FindByUnit(u8 *actorManager, u32 unit);
extern void *UnitActor_FindFree(void *actorPool);
extern u32 Rand_NextU32(s32 z);
extern void UnitActor_SetColor(void *actor, s32 colorBgr555);
extern void UnitActor_SetAlpha(void *actor, s32 alpha);
extern void SpriteInstance_Init(void *instance);
extern u32 Unit_GetProperty(u32 unit, s32 propertyId);
extern s32 UnitActor_ChoosePolygonId(void *actorManager);
extern void UnitActor_SetTileVertexColorUpdatesEnabled(void *actor, s32 enabled);
extern s32 Unit_UsesThreeByTwoFootprint(u32 unit);
extern void *Mem_AllocHeap6(s32 byteCount);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern void SpriteInstance_InitForProjection(void *instance);
extern void UnitActor_SyncTilePlacement(void *actor);
extern void *List_Prepend(void *head, void *node);
extern void UnitActor_QueueAnimation(void *actorManager, void *actor, u32 animationId, u32 facing, u32 animationControlFlags, u32 forceCacheCleanup, u32 prependCommands);
extern void UnitActor_QueueStateAnimation(void *actorManager, void *actor, s32 z);
extern UnitActorCommand *UnitActor_EnqueueCommand(void *actorManager, void *actor);
extern void UnitActor_AddStatusIconEntry(u32 unit);

static inline BOOL fl(u32 unit) { return (Unit_GetProperty(unit, 8) & 0x20) != 0; }
static inline BOOL lt(u32 c) { return c < 0xff; }
typedef struct N {
    u8 p0[0xc]; u32 fc; u32 f10; u32 f14; u32 f18; u8 f1c[0xc]; u8 p1[0x28 - 0x28 + 0]; 
} N;

#pragma opt_strength_reduction off
void *UnitActor_GetOrCreate(UnitActorManager *actorManager, u32 unit, u32 initialAnimationId, u32 initialFacing, u32 animationControlFlags)
{
    UnitActor *actor;
    s32 polygonId;
    u32 randomSeedBase;
    s32 projectionInstanceIndex;
    UnitActor *existingActor = (UnitActor *)UnitActor_FindByUnit((u8 *)actorManager, unit);
    if (existingActor != 0) return existingActor;
    actor = UnitActor_FindFree(actorManager);
    randomSeedBase = *(u32 *)0x027ffc3c;
    actor->randomState = randomSeedBase + Rand_NextU32(0);
    actor->randomMultiplier = 0x5d588b65;
    actor->randomIncrement = 0x269ec3;
    UnitActor_SetColor(actor, 0x7fff);
    UnitActor_SetAlpha(actor, 0x1f);
    actor->unit = unit;
    SpriteInstance_Init(&actor->instance);
    if (fl(unit)) polygonId = 5; else polygonId = UnitActor_ChoosePolygonId(actorManager);
    actor->polygonId = polygonId;
    actor->instance.key = &actor->instance;
    UnitActor_SetTileVertexColorUpdatesEnabled(actor, 1);
    actor->alphaFactor = 0x1f;
    if (Unit_UsesThreeByTwoFootprint(unit) != 0) {
        if (actorManager->projectionInstances == 0) {
            actorManager->projectionInstances = Mem_AllocHeap6(0x1a4);
            MI_CpuFill8(actorManager->projectionInstances, 0, 0x1a4);
            projectionInstanceIndex = 0;
            goto cond;
body:
            SpriteInstance_InitForProjection(actorManager->projectionInstances + projectionInstanceIndex * 0x54);
            ((SpriteInstance *)(actorManager->projectionInstances + projectionInstanceIndex * 0x54))->key = actorManager->projectionInstances + projectionInstanceIndex * 0x54;
            ((SpriteInstance *)(actorManager->projectionInstances + projectionInstanceIndex * 0x54))->polygonId = UnitActor_ChoosePolygonId(actorManager);
            projectionInstanceIndex++;
cond:
            if (projectionInstanceIndex < 5) goto body;
        }
        actorManager->projectionAnimationEntries = Mem_AllocHeap6(0x14);
        MI_CpuFill8(actorManager->projectionAnimationEntries, 0, 0x14);
        actorManager->projectionActor = actor;
    }
    UnitActor_SyncTilePlacement(actor);
    actorManager->activeActorHead = List_Prepend(actorManager->activeActorHead, actor);
    switch (initialAnimationId < 0xff) {
    default:
        UnitActor_QueueAnimation(actorManager, actor, initialAnimationId, initialFacing, animationControlFlags, 0, 0);
        break;
    case 0:
        UnitActor_QueueStateAnimation(actorManager, actor, 0);
        {
            UnitActorCommand *initialCommand = UnitActor_EnqueueCommand(actorManager, actor);
            initialCommand->kind = UNIT_ACTOR_COMMAND_KIND_ANIMATION_SWITCHED;
            initialCommand->flags = UNIT_ACTOR_COMMAND_FLAG_IN_USE | UNIT_ACTOR_COMMAND_FLAG_WAIT_PALETTE_READY;
        }
        break;
    }
    UnitActor_AddStatusIconEntry(unit);
    return actor;
}
