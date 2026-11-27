#include "types.h"
extern void Battle_ResetCurrentActionCommands(void);
s32 ScriptBuiltin_ResetCurrentActionCommands(void)
{
    Battle_ResetCurrentActionCommands();
    return 2;
}
