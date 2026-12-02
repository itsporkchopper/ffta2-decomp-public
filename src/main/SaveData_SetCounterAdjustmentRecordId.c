#include "save_data.h"
extern u8 *SaveData_GetUnitRosterBase(void);
s32 SaveData_SetCounterAdjustmentRecordId(u32 recordId)
{
    u8 *b = SaveData_GetUnitRosterBase();
    if (recordId >= 0x80) {
        b = 0;
    } else {
        SAVE_MAIN_BLOCK_FROM_ROSTER(b)->counterAdjustmentRecordId = recordId;
        b = (u8 *)1;
    }
    return (s32)b;
}
