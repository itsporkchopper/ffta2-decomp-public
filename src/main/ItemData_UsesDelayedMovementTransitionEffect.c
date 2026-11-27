#include "types.h"
extern u8 *ItemData_GetRecord();
BOOL ItemData_UsesDelayedMovementTransitionEffect(void)
{
    return ItemData_GetRecord()[0x12] == 0x44;
}
