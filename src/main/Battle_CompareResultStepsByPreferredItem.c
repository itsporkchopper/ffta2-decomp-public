#include "types.h"

typedef struct { u8 pad[0x10]; u16 h10; } G;
extern G gBattleControl;
typedef struct { u8 pad[6]; u16 h6; } A;

s32 Battle_CompareResultStepsByPreferredItem(A *a, A *b)
{
    u16 y = b->h6;
    u16 x = a->h6;
    if (x == y) return 0;
    if (x == gBattleControl.h10) return -1;
    if (y == gBattleControl.h10) return 1;
    return 0;
}
