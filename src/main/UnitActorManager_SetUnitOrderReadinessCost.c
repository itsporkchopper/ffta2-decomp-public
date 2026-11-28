#include "types.h"
typedef struct { u8 pad[0x26ae]; u16 f; } A;
void UnitActorManager_SetUnitOrderReadinessCost(A *o, u16 unitOrderReadinessCost)
{
    o->f = unitOrderReadinessCost;
}
