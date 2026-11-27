#include "types.h"
typedef struct { u8 p0[0xb]; u8 b; } S;
extern S *AbilityData_GetRecord(s32 a);
extern s32 func_02047104(s32 a);
BOOL Ability_HasOperation0FWithTargetModeNineteen(s32 a)
{
    if (func_02047104(a) == 0) return 0;
    return AbilityData_GetRecord(a)->b == 0x13;
}
