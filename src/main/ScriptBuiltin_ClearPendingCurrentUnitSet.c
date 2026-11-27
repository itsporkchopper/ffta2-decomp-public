#include "types.h"
extern void Battle_ClearPendingCurrentUnitSet(void);
s32 ScriptBuiltin_ClearPendingCurrentUnitSet(void)
{
    Battle_ClearPendingCurrentUnitSet();
    return 2;
}
