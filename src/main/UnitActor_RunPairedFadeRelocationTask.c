#include "types.h"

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

typedef struct ActorPositionTriple {
    u16 x; s16 y; u16 z;
} ActorPositionTriple;

typedef struct PairedFadeContext {
    void *manager;
    ReferenceActorPositionAccess *referenceActor;
    SecondaryActorPositionAccess *secondaryActor;
    ActorPositionTriple savedSecondaryPosition;
    u8 initialFacing;
    u8 finalFacing;
} PairedFadeContext;

typedef struct TaskYieldAccess {
    u8 pad[8];
    PairedFadeContext *context;
    void (*yield)(s32);
} TaskYieldAccess;

extern s32 UnitActor_SwitchAnimation(void *, SecondaryActorPositionAccess *, s32, u8, s32, s32, s32);
extern void UnitActor_SetAlpha(SecondaryActorPositionAccess *, u8);
extern void *List_Remove(void *, void *);
extern void Mem_Free(void *);

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
void UnitActor_RunPairedFadeRelocationTask(TaskYieldAccess *self)
{
    PairedFadeContext *context;
    s32 i;
    s32 gx;
    s32 gz;
    ActorPositionTriple referencePosition;

    context = self->context;
    gx = (s16)(((s16)(context->referenceActor->worldX / 32) * 32) + 0x10);
    gz = (s16)(((s16)(context->referenceActor->worldZ / 32) * 32) + 0x10);
    goto c1;
b1:
    self->yield(1);
c1:
    if (UnitActor_SwitchAnimation(context->manager, context->secondaryActor, 2, context->initialFacing, 0, 0, 0) == 0) goto b1;
    referencePosition = *(ActorPositionTriple *)&context->referenceActor->worldX;
    i = 0;
    goto c2;
b2:
    UnitActor_SetAlpha(context->secondaryActor, (6 - i) * 31 / 6);
    context->secondaryActor->worldHeight += 5;
    context->referenceActor->worldX = (s16)referencePosition.x + (i * (gx - (s16)referencePosition.x)) / 6;
    context->referenceActor->worldZ = (s16)referencePosition.z + (i * (gz - (s16)referencePosition.z)) / 6;
    self->yield(1);
    i++;
c2:
    if (i < 6) goto b2;
    context->referenceActor->worldX = gx;
    context->referenceActor->worldZ = gz;
    UnitActor_SetAlpha(context->secondaryActor, 0);
    *(ActorPositionTriple *)&context->secondaryActor->worldX = context->savedSecondaryPosition;
    goto c3;
b3:
    self->yield(1);
c3:
    if (UnitActor_SwitchAnimation(context->manager, context->secondaryActor, 2, context->finalFacing, 0, 0, 0) == 0) goto b3;
    i = 0;
    goto c4;
b4:
    UnitActor_SetAlpha(context->secondaryActor, i * 31 / 6);
    context->secondaryActor->worldHeight = (s16)context->savedSecondaryPosition.y + ((6 - i) * 32) / 6;
    self->yield(1);
    i++;
c4:
    if (i < 6) goto b4;
    context->secondaryActor->worldHeight = (s16)context->savedSecondaryPosition.y;
    UnitActor_SetAlpha(context->secondaryActor, 0x1f);
    goto c5;
b5:
    self->yield(1);
c5:
    if (UnitActor_SwitchAnimation(context->manager, context->secondaryActor, 3, context->finalFacing, 0, 0, 0) == 0) goto b5;
    context->secondaryActor->commandHead->flags = 0;
    context->secondaryActor->commandHead = List_Remove(context->secondaryActor->commandHead, context->secondaryActor->commandHead);
    Mem_Free(context);
}
