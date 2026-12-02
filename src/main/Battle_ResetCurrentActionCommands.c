#include "types.h"
extern u8 *Battle_GetContext(void);
extern s32 Battle_ResetActionCommands(u8 *self);
s32 Battle_ResetCurrentActionCommands(void)
{
    return Battle_ResetActionCommands(Battle_GetContext());
}
