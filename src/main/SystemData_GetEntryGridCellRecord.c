#include "entry_data.h"

EntryGridCellRecord *SystemData_GetEntryGridCellRecord(s32 idx)
{
    EntryGridCellRecord *t = SystemData_GetTable(SYSTEM_DATA_ENTRY_GRID_CELL);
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
