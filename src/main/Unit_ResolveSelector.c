#include "types.h"
extern u32 func_020b57b0();
extern u32 Battle_FindUnitBySelector();
extern u32 Battle_GetUnitBySlotIndex();
extern u32 func_020b58bc();
extern u32 Battle_FindUnitByTemplate();
u32 Unit_ResolveSelector(u32 a)
{
    if (a >= 0xf8) return func_020b57b0();
    if (a >= 0xc0) return Battle_FindUnitBySelector();
    if (a >= 0x80) return Battle_GetUnitBySlotIndex((u8)(a - 0x80) + 1);
    if (a >= 0x7f) return func_020b58bc();
    return Battle_FindUnitByTemplate();
}
