#include "types.h"
typedef struct { u8 a; u8 pad[15]; } E;
extern E gBattleFirstUnitWindowSelectedSlotIndex[];
extern s32 Battle_GetUnitBySlotIndex(s32 a);
s32 Battle_GetUnitWindowSelectedUnit(s32 i)
{
    u8 v = gBattleFirstUnitWindowSelectedSlotIndex[i].a;
    if (v == 0) {
        return 0;
    }
    return Battle_GetUnitBySlotIndex(v);
}
