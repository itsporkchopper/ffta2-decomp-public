#include "entry_data.h"
extern void MenuWidget_DecodeEntryResultValues(void *, u32, u32);
void MenuWidget_GetEntryResultValues(u32 entryId, u32 resultValuesOut, u32 includeFourthResult)
{
    MenuEntryDefinition *entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    if (entryDefinition == 0 || resultValuesOut == 0) {
        return;
    }
    MenuWidget_DecodeEntryResultValues(entryDefinition, resultValuesOut, includeFourthResult);
}
