#include "types.h"
extern u32 func_020ca0dc(u32 a);
extern u32 func_020ca0f8(u32 a, u32 b, u32 c);
u32 Battle_FindAiAbilityUnitRecord(u32 a, u32 b, u32 c)
{
    return func_020ca0f8(func_020ca0dc(a), b, c);
}
