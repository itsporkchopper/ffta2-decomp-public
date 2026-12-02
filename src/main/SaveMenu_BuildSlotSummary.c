#include "save_data.h"

extern SaveMetadata *SaveData_GetMetadata(void);
extern u32 SaveData_GetByteVariable(u32 variableIndex);
extern u32 SaveData_GetFlag(u32 flagIndex);
extern u32 UnitRoster_GetSaveSummaryGrowthStage(void);
extern u32 UnitRoster_CountUnits(void);
extern u32 SaveData_GetFlaggedEntryCount(void);

typedef struct { u16 a, b; } Pt;
#pragma opt_strength_reduction off
void SaveMenu_BuildSlotSummary(u8 *summaryOut, u8 n)
{
    SaveMetadata *saveMetadata;
    u32 v;
    s32 i;
    saveMetadata = SaveData_GetMetadata();
    v = SaveData_GetByteVariable(4);
    if (SaveData_GetFlag(0xe) != 0) v = (u16)(v | 0x8000);
    summaryOut[0x1f] = UnitRoster_GetSaveSummaryGrowthStage();
    *(Pt *)(summaryOut + 0x20) = *(Pt *)&saveMetadata->playTimeHours;
    *(u32 *)summaryOut = UnitRoster_CountUnits();
    *(u32 *)(summaryOut + 4) = SaveData_GetFlaggedEntryCount();
    *(u16 *)(summaryOut + 0x1c) = v;
    summaryOut[0x1e] = n;
    i = 0;
    goto c;
b:
    summaryOut[8 + i] = saveMetadata->nameEntryModeZeroText[i];
    i++;
c:
    if (i < 10) goto b;
}
