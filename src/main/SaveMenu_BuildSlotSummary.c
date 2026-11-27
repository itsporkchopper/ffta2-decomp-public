#include "types.h"

extern u8 *SaveData_GetMetadata(void);
extern u32 SaveData_GetByteVariable(u32 a);
extern u32 SaveData_GetFlag(u32 a);
extern u32 UnitRoster_GetSaveSummaryGrowthStage(void);
extern u32 UnitRoster_CountUnits(void);
extern u32 SaveData_GetFlaggedEntryCount(void);

typedef struct { u16 a, b; } Pt;
#pragma opt_strength_reduction off
void SaveMenu_BuildSlotSummary(u8 *d, u8 n)
{
    u8 *s;
    u32 v;
    s32 i;
    s = SaveData_GetMetadata();
    v = SaveData_GetByteVariable(4);
    if (SaveData_GetFlag(0xe) != 0) v = (u16)(v | 0x8000);
    d[0x1f] = UnitRoster_GetSaveSummaryGrowthStage();
    *(Pt *)(d + 0x20) = *(Pt *)(s + 0x48);
    *(u32 *)d = UnitRoster_CountUnits();
    *(u32 *)(d + 4) = SaveData_GetFlaggedEntryCount();
    *(u16 *)(d + 0x1c) = v;
    d[0x1e] = n;
    i = 0;
    goto c;
b:
    d[8 + i] = s[0x2c + i];
    i++;
c:
    if (i < 10) goto b;
}
