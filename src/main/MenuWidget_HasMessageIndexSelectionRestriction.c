#include "entry_data.h"

s32 MenuWidget_HasMessageIndexSelectionRestriction(u32 messageIndex)
{
    if (messageIndex >= 0x41) return 0;
    if (SystemData_GetMessageIndexRecord(messageIndex)->selectionRestriction != 0) return 1;
    return 0;
}
