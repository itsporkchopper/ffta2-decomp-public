#include "types.h"

typedef struct TaskCommandAccess {
    u8 pad[0x10];
    u8 kind;
    u8 facing;
    u16 flags;
    void *callback;
    void *context;
} TaskCommandAccess;

typedef struct WeaponTileAnimationContext {
    void *manager;
    void *actor;
    u16 weaponId;
    u8 targetTileX;
    u8 targetTileY;
} WeaponTileAnimationContext;

extern TaskCommandAccess *UnitActor_EnqueueCommand(void *, void *);
extern u8 UnitActor_GetDirection(void *);
extern void *Mem_AllocHeap5(u32);
extern void *UnitActor_GetUnit(void *);
extern u16 Unit_GetNthWeapon(void *, u32);
extern void UnitActor_RunWeaponTileAnimationTask(void *);

void UnitActor_QueueWeaponTileAnimation(void *manager, void *actor, u8 targetTileX, u8 targetTileY)
{
    TaskCommandAccess *command = UnitActor_EnqueueCommand(manager, actor);
    WeaponTileAnimationContext *context;
    command->kind = 6;
    command->flags = 1;
    command->facing = UnitActor_GetDirection(actor);
    command->callback = UnitActor_RunWeaponTileAnimationTask;
    context = command->context = Mem_AllocHeap5(0xc);
    context->manager = manager;
    context->actor = actor;
    context->weaponId = Unit_GetNthWeapon(UnitActor_GetUnit(actor), 0);
    context->targetTileX = targetTileX;
    context->targetTileY = targetTileY;
    command = UnitActor_EnqueueCommand(manager, actor);
    command->kind = 7;
    command->flags = 1;
}
