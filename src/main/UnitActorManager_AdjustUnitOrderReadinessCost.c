#include "types.h"
typedef struct { u8 pad[0x26ae]; u16 unitOrderReadinessCost; } A;
void UnitActorManager_AdjustUnitOrderReadinessCost(A *actorManager, s32 readinessCostDelta)
{
    s32 newUnitOrderReadinessCost = actorManager->unitOrderReadinessCost + readinessCostDelta;
    if (newUnitOrderReadinessCost < 0) newUnitOrderReadinessCost = 0;
    if (newUnitOrderReadinessCost > 100) newUnitOrderReadinessCost = 100;
    actorManager->unitOrderReadinessCost = newUnitOrderReadinessCost;
}
