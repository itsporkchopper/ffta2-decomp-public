#include "types.h"
extern u8 *Battle_GetContext(void);
extern s32 Battle_ResetActionCommands(u8 *g);
s32 func_020c3cd4(void)
{
    return Battle_ResetActionCommands(Battle_GetContext());
}
