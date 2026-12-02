#include "entry_data.h"
u32 MenuWidget_GetEntryGridOrder(u32 x)
{
    MenuEntryDefinition *entryDefinition;
    if (x >= 0x200) {
        return 0xffff;
    }
    entryDefinition = SystemData_GetMenuEntryDefinition(x);
    if (entryDefinition == 0) {
        return 0xffff;
    }
    if (entryDefinition->gridFlags.shownOnGrid == 0) {
        return 0xffff;
    }
    return entryDefinition->gridOrder;
}
