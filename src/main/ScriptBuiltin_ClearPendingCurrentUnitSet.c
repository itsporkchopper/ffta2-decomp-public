#include "types.h"
extern void Battle_ClearPendingCurrentUnitSet(void);
s32 ScriptBuiltin_ClearPendingCurrentUnitSet(void *vmContext, u32 functionId)
{
    Battle_ClearPendingCurrentUnitSet();
    return 2;
}
