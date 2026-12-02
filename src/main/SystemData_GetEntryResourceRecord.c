#include "entry_data.h"

EntryResourceRecord *SystemData_GetEntryResourceRecord(s32 idx)
{
    EntryResourceRecord *t = SystemData_GetTable(SYSTEM_DATA_ENTRY_RESOURCE);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 511) {
        idx = 511;
    }
    return &t[idx];
}
