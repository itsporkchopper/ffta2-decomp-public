#include "types.h"
extern struct { u32 pad[2]; u32 n; } gBattleControl;
BOOL func_0206f124(void)
{
    return gBattleControl.n == 0;
}
