#include "types.h"

s32 BattleMenu_MapAbilityKindToChoiceType(s32 x)
{
    switch (x) {
    case 6: return 3;
    case 9: return 5;
    case 2: return 7;
    case 3: return 8;
    case 7: return 9;
    case 8: return 10;
    default: return -1;
    }
}
