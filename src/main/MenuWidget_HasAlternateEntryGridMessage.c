#include "entry_data.h"
BOOL MenuWidget_HasAlternateEntryGridMessage(u32 entryId)
{
    MenuEntryDefinition *entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    if (entryDefinition == 0) return 0;
    if (entryId >= 0x200) return 0;
    return entryDefinition->unk_12 != 0xfe;
}
