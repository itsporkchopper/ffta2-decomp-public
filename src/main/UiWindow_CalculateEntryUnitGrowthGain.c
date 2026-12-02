#include "types.h"
typedef struct { u8 p[3]; u8 f3; } EntryTemplateDataPrefixView;
extern EntryTemplateDataPrefixView *ResourceLoad_GetEntryTemplateData(void);
extern u32 Unit_GetProperty(void *, u32);
u8 UiWindow_CalculateEntryUnitGrowthGain(s32 baseGrowthGain, void *unit, u32 resultCode)
{
    EntryTemplateDataPrefixView *entryTemplateData;
    if (baseGrowthGain == 0) return 0;
    switch (resultCode) { case 4: case 5: case 6: return 0; }
    entryTemplateData = ResourceLoad_GetEntryTemplateData();
    if (entryTemplateData != 0) {
        u32 v = Unit_GetProperty(unit, 0xe) & 0xff;
        if (v > entryTemplateData->f3) {
            baseGrowthGain -= (baseGrowthGain * (s32)((v - entryTemplateData->f3) & 0xff)) / 10;
        }
    }
    if (baseGrowthGain <= 0) baseGrowthGain = 1;
    return baseGrowthGain;
}