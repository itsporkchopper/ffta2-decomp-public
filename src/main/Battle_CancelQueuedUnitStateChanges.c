#include "types.h"

typedef struct StateChangeRecordView {
    struct StateChangeRecordView *next;
    u8 pad4[0xc];
    s32 unit;
    u16 stateChangeKind;
    u16 sameUnitSelfEffectRequested : 1;
    u16 equipmentRecoveryUseRecorded : 1;
} StateChangeRecordView;

extern void Unit_ResetEquipmentRecoveryUse(s32);

void Battle_CancelQueuedUnitStateChanges(u8 *stateChangeAndFollowupContext, s32 unit)
{
    StateChangeRecordView *stateChangeRecord = *(StateChangeRecordView **)(stateChangeAndFollowupContext + 0xc);
    StateChangeRecordView *nextRecord;
    goto cond;
body:
    nextRecord = stateChangeRecord->next;
    if (stateChangeRecord->unit == unit && stateChangeRecord->sameUnitSelfEffectRequested) {
        if (stateChangeRecord->equipmentRecoveryUseRecorded) Unit_ResetEquipmentRecoveryUse(stateChangeRecord->unit);
        stateChangeRecord->equipmentRecoveryUseRecorded = 0;
        stateChangeRecord->sameUnitSelfEffectRequested = 0;
        stateChangeRecord->stateChangeKind = 0;
    }
    stateChangeRecord = nextRecord;
cond:
    if (stateChangeRecord != 0) goto body;
}
