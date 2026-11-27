#include "types.h"

typedef struct { u32 a, b, c, d; } V4;
extern V4 gBattleMenuChoiceResult;

void BattleMenu_CopyChoiceResult(V4 *p)
{
    if (p) {
        *p = gBattleMenuChoiceResult;
    }
}
