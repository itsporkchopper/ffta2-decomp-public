#include "battle_ai_random_comparator.h"

extern s32 Rand_GetTernarySign(void);

BattleAiRandomComparator const gBattleAiRandomSortComparator[1] = { Rand_GetTernarySign };
