#include "types.h"
typedef struct {
    u8 pad[0x10];
    u32 unit;
    u16 stateChangeKind;
    u16 sameUnitSelfEffectRequested : 1;
    u16 equipmentRecoveryUseRecorded : 1;
    u16 b2 : 1;
    u16 dropQueryOverrideRequested : 1;
} StateChangeRecordView;
typedef struct { u8 pad[0xc]; void *stateChangeRecordHead; } StateChangeAndFollowupContextView;
extern StateChangeRecordView *Battle_ReserveStateChangeOrTileInteractionRecord(StateChangeAndFollowupContextView *stateChangeAndFollowupContext);
extern void *List_Append(void *head, StateChangeRecordView *node);
void Battle_AppendUnitStateChangeRecord(u32 unit, u32 b, u32 fadeOutRequested, u32 sameUnitSelfEffectRequested, u32 equipmentRecoveryUseRecorded, u32 f, u32 dropQueryOverrideRequested, StateChangeAndFollowupContextView *stateChangeAndFollowupContext)
{
    StateChangeRecordView *stateChangeRecord = Battle_ReserveStateChangeOrTileInteractionRecord(stateChangeAndFollowupContext);
    stateChangeRecord->unit = unit;
    if (fadeOutRequested != 0) {
        stateChangeRecord->stateChangeKind = 2;
    } else if (b != 0) {
        stateChangeRecord->stateChangeKind = 1;
    } else {
        stateChangeRecord->stateChangeKind = 0;
    }
    stateChangeRecord->sameUnitSelfEffectRequested = (u16)sameUnitSelfEffectRequested;
    stateChangeRecord->equipmentRecoveryUseRecorded = (u16)equipmentRecoveryUseRecorded;
    stateChangeRecord->dropQueryOverrideRequested = (u16)dropQueryOverrideRequested;
    stateChangeAndFollowupContext->stateChangeRecordHead = List_Append(stateChangeAndFollowupContext->stateChangeRecordHead, stateChangeRecord);
}
