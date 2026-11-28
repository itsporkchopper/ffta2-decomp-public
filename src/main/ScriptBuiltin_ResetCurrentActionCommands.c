#include "types.h"
extern void Battle_ResetCurrentActionCommands(void);
s32 ScriptBuiltin_ResetCurrentActionCommands(void *vmContext, u32 functionId)
{
    Battle_ResetCurrentActionCommands();
    return 2;
}
