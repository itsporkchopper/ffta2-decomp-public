#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u32 Rand_NextU32(s32 a);
u16 Battle_NextRandomU16(void)
{
    BattleRandomState *randomState;
    if (Battle_GetContext() == 0) return Rand_NextU32(0);
    randomState = &Battle_GetContext()->random;
    randomState->state = randomState->multiplier * randomState->state + randomState->increment;
    return randomState->state >> 16;
}
