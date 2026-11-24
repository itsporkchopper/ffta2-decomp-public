#include "types.h"
extern struct { u32 pad[3]; u32 n; } gBattleControl;
u32 func_0206f714(void)
{
    return gBattleControl.n;
}
