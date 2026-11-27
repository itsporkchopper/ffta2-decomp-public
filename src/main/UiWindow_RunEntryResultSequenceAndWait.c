#include "types.h"

typedef struct {
    u32 pad[3];
    void (*cb)(s32);
} Cb;

extern struct { u32 pad[1]; u32 f4; } gUiWindowEntryUnitGrowthResultsFlowMode;
extern BOOL UiWindow_PreparePendingEntryResults(void);
extern void UiWindow_HandleEntryResultSequenceMessage(void);
extern void UiObj_Create(s32, s32, void *, s32);
extern void MenuWidget_ClearPendingEntryResultValuesFlag(void);
extern void MenuWidget_ClearStateFourEntryResultFlag(void);
extern void MenuWidget_RefreshAllEntryConditionStates(void);

BOOL UiWindow_RunEntryResultSequenceAndWait(Cb *p)
{
    if (UiWindow_PreparePendingEntryResults() == 0) {
        return 0;
    }
    UiObj_Create(0, 0xb8, UiWindow_HandleEntryResultSequenceMessage, 0);
w:
    if (gUiWindowEntryUnitGrowthResultsFlowMode.f4 != 0) {
        p->cb(1);
        goto w;
    }
    MenuWidget_ClearPendingEntryResultValuesFlag();
    MenuWidget_ClearStateFourEntryResultFlag();
    MenuWidget_RefreshAllEntryConditionStates();
    return 1;
}
