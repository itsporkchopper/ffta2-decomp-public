#include "types.h"
extern void Battle_ReplaceWorkingEntrySlotUnits(void);
s32 ScriptBuiltin_ReplaceWorkingEntrySlotUnits(void *vmContext, u32 functionId)
{
    Battle_ReplaceWorkingEntrySlotUnits();
    return 2;
}
