#include "types.h"
extern u8 Unit_GetRecordedBattleOutcomeByte(u32 a, u32 b);
BOOL func_020670e4(u32 a)
{
    return (Unit_GetRecordedBattleOutcomeByte(a, 3) & 0x20) != 0;
}
