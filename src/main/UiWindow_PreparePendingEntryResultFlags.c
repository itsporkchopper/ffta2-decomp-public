#include "types.h"
#pragma opt_loop_invariants off

extern s32 MenuWidget_GetEntryGroupResultProcessingPendingFlag(void);
extern s32 MenuWidget_CollectFilteredEntryIdsThunk(s32, u16 *, s32);
extern void MenuWidget_MarkRepresentativeEntryGroupFlaggedIfSummaryState2Or3(u16);
extern void MenuWidget_ApplyEntryGroupResultCountdown(u16);
extern void SaveData_UpdateFlaggedEntryCount(void);
extern void MenuWidget_ClearEntryGroupResultProcessingPendingFlag(void);
extern s32 MenuWidget_GetStateFourEntryResultFlag(void);
extern s32 MenuWidget_GetPendingEntryResultValuesFlag(void);
extern void MenuWidget_RefreshAllEntryConditionStates(void);

s32 UiWindow_PreparePendingEntryResultFlags(void)
{
    u16 buf[16];
    s32 r4 = 0;
    s32 n;
    s32 i;
    s32 r5;
    if (MenuWidget_GetEntryGroupResultProcessingPendingFlag() != 0) {
        for (;;) {
            n = MenuWidget_CollectFilteredEntryIdsThunk(0x8019c00, buf, 0x10);
            if (n == 0) {
                break;
            }
            i = r4;
            goto cond;
        body:
            MenuWidget_MarkRepresentativeEntryGroupFlaggedIfSummaryState2Or3(buf[i]);
            MenuWidget_ApplyEntryGroupResultCountdown(buf[i]);
            i++;
        cond:
            if ((u32)i < (u32)n) goto body;
        }
        SaveData_UpdateFlaggedEntryCount();
        MenuWidget_ClearEntryGroupResultProcessingPendingFlag();
        r4 = 1;
    }
    r5 = 0;
    if (MenuWidget_GetStateFourEntryResultFlag() != 0) {
        r5 |= 2;
    }
    if (MenuWidget_GetPendingEntryResultValuesFlag() != 0) {
        r5 |= 1;
    }
    if (r4 != 0) {
        if (r5 == 0) {
            MenuWidget_RefreshAllEntryConditionStates();
        }
    }
    return r5;
}
