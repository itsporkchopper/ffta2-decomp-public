#include "types.h"

extern void BattleMenu_CopyChoiceResult(void *);

s32 func_021138c8(void)
{
    s32 b[4];
    s32 r;
    BattleMenu_CopyChoiceResult(b);
    r = b[1];
    if (b[0] != 0x10000006) r = 0;
    return r;
}
