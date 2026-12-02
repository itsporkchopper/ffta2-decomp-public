#ifndef FFTA2_BATTLE_AI_RANDOM_COMPARATOR_H
#define FFTA2_BATTLE_AI_RANDOM_COMPARATOR_H

#include "types.h"

typedef s32 (*BattleAiRandomComparator)(void);

extern BattleAiRandomComparator const gBattleAiRandomSortComparator[];

#endif
