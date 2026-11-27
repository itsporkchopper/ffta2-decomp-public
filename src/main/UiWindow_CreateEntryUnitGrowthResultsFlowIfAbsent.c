#include "types.h"
typedef struct { u16 a; u8 b; u8 c; u32 f4; void *f8; u32 fc; } L;
typedef struct { u8 f0; u8 pad[7]; u32 f8; } G;
extern u8 gUiWindowEntryUnitGrowthResultsFlowMode;
extern void UiObj_Create(s32, s32, void *, void *);
extern void UiWindow_HandleEntryGrowthAndItemRewardsMessage(void);
void UiWindow_CreateEntryUnitGrowthResultsFlowIfAbsent(u16 a, u8 *b)
{
    L l;
    u32 n;
    if (((G *)&gUiWindowEntryUnitGrowthResultsFlowMode)->f8 != 0) return;
    l.a = a;
    l.b = gUiWindowEntryUnitGrowthResultsFlowMode;
    n = b[0x20];
    if (n > 0x63) n = 0x63;
    l.c = n;
    l.f8 = &l;
    gUiWindowEntryUnitGrowthResultsFlowMode = 0;
    UiObj_Create(0, 0x94, UiWindow_HandleEntryGrowthAndItemRewardsMessage, &l.f4);
}
