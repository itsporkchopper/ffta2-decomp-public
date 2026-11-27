#include "types.h"
extern BOOL Unit_IsType89(u32);
extern BOOL func_02065d94(u32);
extern BOOL func_02065fb4(u32);
extern u8 *Unit_GetProperty(u32, u32);
void Unit_SetBattleDirectionIfAllowed(u32 a, u8 b)
{
    if (Unit_IsType89(a)) return;
    if (func_02065d94(a)) return;
    if (func_02065fb4(a)) return;
    Unit_GetProperty(a, 1)[10] = b;
}
