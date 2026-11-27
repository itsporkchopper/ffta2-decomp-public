#include "types.h"
#pragma opt_common_subs off

typedef struct CommandFlagsAccess {
    u8 pad[0x12];
    u16 flags;
} CommandFlagsAccess;

typedef struct SecondaryActorPositionAccess {
    u8 pad[0x30];
    s16 worldX;
    s16 worldHeight;
    s16 worldZ;
    u8 pad2[0xc4 - 0x36];
    CommandFlagsAccess *commandHead;
} SecondaryActorPositionAccess;

typedef struct ReferenceActorPositionAccess {
    u8 pad[0x30];
    s16 worldX;
    s16 worldHeight;
    s16 worldZ;
} ReferenceActorPositionAccess;

typedef struct PairedFadeContext {
    void *manager;
    ReferenceActorPositionAccess *referenceActor;
    SecondaryActorPositionAccess *secondaryActor;
    u8 fc[6];
    u8 facing;
} PairedFadeContext;

typedef struct TaskYieldAccess {
    u8 pad[8];
    PairedFadeContext *context;
    void (*yield)(s32);
} TaskYieldAccess;

typedef struct ActorPositionTriple {
    u16 x, y, z;
} ActorPositionTriple;



extern void Dir_GetDelta(u8, s8 *, s8 *);
extern void UnitActor_SetVisible(SecondaryActorPositionAccess *, s32);
extern s32 UnitActor_SwitchAnimation(void *, SecondaryActorPositionAccess *, s32, u8, s32, s32, s32);
extern void UnitActor_GetTilePosition(ReferenceActorPositionAccess *, u8 *, u8 *);
extern void *UnitActor_GetUnit(SecondaryActorPositionAccess *);
extern s16 Unit_GetMovementTileHeight(void *, u8, u8);
extern void UnitActor_SetAlpha(SecondaryActorPositionAccess *, u8);
extern void *List_Remove(void *, void *);
extern void Mem_Free(void *);

#pragma opt_strength_reduction off
void UnitActor_RunPairedFadeInTask(TaskYieldAccess *self)
{
    s32 dx;
    ActorPositionTriple secondaryPosition;
    s8 directionDelta[2];
    s32 z1;
    s32 x1;
    u8 referenceTile[2];
    s32 z2;
    s32 x2;
    ActorPositionTriple referencePosition;
    PairedFadeContext *context;
    s32 i;
    s32 dz;

    context = self->context;
    Dir_GetDelta(context->facing, &directionDelta[1], &directionDelta[0]);
    UnitActor_SetVisible(context->secondaryActor, 0);
    goto cond;
body:
    self->yield(1);
cond:
    if (UnitActor_SwitchAnimation(context->manager, context->secondaryActor, 3, context->facing, 0, 0, 0) == 0) goto body;
    context->secondaryActor->worldHeight += 0x30;
    self->yield(1);
    context->secondaryActor->worldX = context->referenceActor->worldX + directionDelta[1] * 8;
    context->secondaryActor->worldZ = context->referenceActor->worldZ + directionDelta[0] * 8;
    referencePosition = *(ActorPositionTriple *)&context->referenceActor->worldX;
    UnitActor_GetTilePosition(context->referenceActor, &referenceTile[1], &referenceTile[0]);
    context->secondaryActor->worldHeight = Unit_GetMovementTileHeight(UnitActor_GetUnit(context->secondaryActor), referenceTile[1], referenceTile[0]);
    secondaryPosition = *(ActorPositionTriple *)&context->secondaryActor->worldX;
    UnitActor_SetVisible(context->secondaryActor, 1);
    UnitActor_SetAlpha(context->secondaryActor, 0);
    i = 0;
    x2 = (s16)secondaryPosition.x;
    z2 = (s16)secondaryPosition.z;
    x1 = (s16)referencePosition.x;
    z1 = (s16)referencePosition.z;
    goto lc;
lb:
    {
        UnitActor_SetAlpha(context->secondaryActor, i * 31 / 6);
        dx = directionDelta[0];
        context->secondaryActor->worldX = x2 + (6 - i) * dx * 2;
        dz = directionDelta[1];
        context->secondaryActor->worldZ = z2 + (6 - i) * dz * 2;
        context->referenceActor->worldX = x1 - (i * dz * 8) / 6;
        context->referenceActor->worldZ = z1 - (i * dx * 8) / 6;
        self->yield(1);
        i++;
    }
lc:
    if (i < 6) goto lb;
    UnitActor_SetAlpha(context->secondaryActor, 0x1f);
    *(ActorPositionTriple *)&context->secondaryActor->worldX = secondaryPosition;
    context->referenceActor->worldX = (s16)referencePosition.x - directionDelta[1] * 8;
    context->referenceActor->worldZ = (s16)referencePosition.z - directionDelta[0] * 8;
    context->secondaryActor->commandHead->flags = 0;
    context->secondaryActor->commandHead = List_Remove(context->secondaryActor->commandHead, context->secondaryActor->commandHead);
    Mem_Free(context);
}
