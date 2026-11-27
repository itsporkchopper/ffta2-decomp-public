#include "types.h"

extern void BattleMenu_CopyChoiceResult(void *);

s32 func_021138ac(void)
{
    s32 b[4];
    BattleMenu_CopyChoiceResult(b);
    return b[0];
}
