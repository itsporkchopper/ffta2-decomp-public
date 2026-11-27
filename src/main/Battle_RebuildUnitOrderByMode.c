#include "types.h"
extern u8 *Battle_GetContext(void);
extern void Battle_RebuildUnitOrderList(void *, s32);
void Battle_RebuildUnitOrderByMode(s32 a)
{
    Battle_RebuildUnitOrderList(Battle_GetContext() + 0x1b8 + 0x9c00, a);
}
