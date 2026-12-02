#include "entry_data.h"
u32 MenuWidget_GetEntryInitialDayCountdown(u32 entryId)
{
    MenuEntryDefinition *entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    if (entryDefinition != 0) return entryDefinition->initialDayCountdown;
    return 0;
}
