#include "types.h"
typedef struct { u8 pad[0x26ae]; u16 unitOrderReadinessCost; } A;
void UnitActorManager_SetUnitOrderReadinessCost(A *actorManager, u16 unitOrderReadinessCost)
{
    actorManager->unitOrderReadinessCost = unitOrderReadinessCost;
}
