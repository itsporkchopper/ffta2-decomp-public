#include "types.h"

typedef struct W {
    u8 pad[0x4c4];
    u16 pad2;
} W;

typedef struct ActorCommandAccess {
    u8 pad[0xc4];
    struct CommandFlagsAccess *commandHead;
} ActorCommandAccess;

typedef struct CommandFlagsAccess {
    u8 pad[0x12];
    u16 flags;
} CommandFlagsAccess;

typedef struct WeaponTileAnimationContext {
    void *manager;
    ActorCommandAccess *actor;
    u16 weaponId;
    u8 targetTileX;
    u8 targetTileY;
} WeaponTileAnimationContext;

typedef struct TaskYieldAccess {
    u8 pad[8];
    WeaponTileAnimationContext *context;
    void (*yield)(s32);
} TaskYieldAccess;

typedef struct BattleGateAccess {
    u8 pad[0x3dd0];
    s32 f3dd0;
} BattleGateAccess;

extern void UnitActor_GetTilePosition(void *, u8 *, u8 *);
extern s32 Map_ClassifyTileHeightDifference(s32, s32, s32, s32);
extern s32 Dir_FromDelta(s8, s8);
extern s32 UnitActor_PrepareWeaponAnimationLayers(void *, void *, u16, s32, s32, s32, s32, void *);
extern BattleGateAccess *Battle_GetContext(void);
extern void *List_Remove(void *, void *);
extern void UnitActor_QueueAnimation(void *, void *, s32, s32, s32, s32, s32);
extern void *List_Append(void *, void *);
extern void Mem_Free(void *);

void UnitActor_RunWeaponTileAnimationTask(TaskYieldAccess *self)
{
    WeaponTileAnimationContext *context = self->context;
    u8 sourceTile[2];
    s32 heightRelation, animationId, facing;
    CommandFlagsAccess *remainingCommands;
    UnitActor_GetTilePosition(context->actor, &sourceTile[1], &sourceTile[0]);
    heightRelation = Map_ClassifyTileHeightDifference(sourceTile[1], sourceTile[0], context->targetTileX, context->targetTileY);
    facing = Dir_FromDelta(context->targetTileX - sourceTile[1], context->targetTileY - sourceTile[0]);
    animationId = UnitActor_PrepareWeaponAnimationLayers(context->manager, context->actor, context->weaponId, 0, 0x31f, heightRelation, 0, self);
    goto cond;
body:
    self->yield(1);
cond:
    if (Battle_GetContext()->f3dd0 != 0) goto body;
    context->actor->commandHead->flags = 0;
    context->actor->commandHead = List_Remove(context->actor->commandHead, context->actor->commandHead);
    remainingCommands = context->actor->commandHead;
    context->actor->commandHead = 0;
    UnitActor_QueueAnimation(context->manager, context->actor, animationId, facing, 0, 0, 0);
    if (remainingCommands != 0) {
        context->actor->commandHead = List_Append(context->actor->commandHead, remainingCommands);
    }
    Mem_Free(context);
}
