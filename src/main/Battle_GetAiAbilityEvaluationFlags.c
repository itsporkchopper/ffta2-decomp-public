#include "types.h"
u32 Battle_GetAiAbilityEvaluationFlags(u8 *o)
{
    return *(u16 *)(o + 0x78);
}
