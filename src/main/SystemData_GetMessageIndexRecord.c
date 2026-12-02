#include "entry_data.h"

MessageIndexRecord *SystemData_GetMessageIndexRecord(s32 idx)
{
    MessageIndexRecord *t = SystemData_GetTable(SYSTEM_DATA_MESSAGE_INDEX);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 64) {
        idx = 64;
    }
    return &t[idx];
}
