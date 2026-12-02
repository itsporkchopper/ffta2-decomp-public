#include "types.h"

u32 gBattleUnitTable[18];

u8 *Battle_GetUnitTable(void)
{
    return (u8 *)gBattleUnitTable;
}
