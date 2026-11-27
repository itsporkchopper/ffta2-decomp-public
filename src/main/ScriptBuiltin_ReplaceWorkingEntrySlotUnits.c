#include "types.h"
extern void Battle_ReplaceWorkingEntrySlotUnits(void);
s32 ScriptBuiltin_ReplaceWorkingEntrySlotUnits(void)
{
    Battle_ReplaceWorkingEntrySlotUnits();
    return 2;
}
