#include "types.h"
typedef struct { u8 pad[0x12]; u16 flags; } T;
extern T *UnitActor_FindFreeCommand(u32);
extern u32 List_Prepend(u32, T *);
T *UnitActor_PrependCommand(u32 manager, u8 *actor)
{
    T *command = UnitActor_FindFreeCommand(manager);
    command->flags = 1;
    *(u32 *)(actor + 0xc4) = List_Prepend(*(u32 *)(actor + 0xc4), command);
    return command;
}
