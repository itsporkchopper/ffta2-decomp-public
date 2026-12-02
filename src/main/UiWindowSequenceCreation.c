#include "types.h"

typedef struct {
    s32 messageId;
    char *sequenceArguments;
    s32 sequenceMode;
} UiWindowSequenceInitMessage;

typedef struct {
    s32 messageId;
    s32 recordIndex;
    s32 reserved;
} UiWindowIndexedInitMessage;

extern s32 gUiWindows[];
extern char gUiWindowDefaultSequenceArguments[];
extern struct {
    u32 precedingWord;
    s32 fiveChoiceIndex;
} gUiWindowSharedTextChoiceAndSequenceStorage;

extern void *UiObj_Create(void *objectStorage, u32 size, u32 handlerAddress, void *initMessage);

extern void UiWindow_HandleEntryTitleSequenceMessage(void);

void UiWindow_CreateEntryTitleSequenceIfAbsent(char *sequenceArguments)
{
    UiWindowSequenceInitMessage initMessage;

    if (gUiWindows[0] != 0) return;
    if (sequenceArguments == 0) sequenceArguments = gUiWindowDefaultSequenceArguments;
    initMessage.sequenceArguments = sequenceArguments;
    UiObj_Create(0, 0x1ac, (u32)UiWindow_HandleEntryTitleSequenceMessage, &initMessage);
}

s32 UiWindow_IsEntryTitleSequenceAbsent(void)
{
    switch (gUiWindows[0]) {
    default: return 0;
    case 0: return 1;
    }
}

extern void UiWindow_HandleBattleStartBannerSequenceMessage(void);

void UiWindow_CreateBattleStartBannerSequenceIfAbsent(char *sequenceArguments)
{
    UiWindowSequenceInitMessage initMessage;

    if (gUiWindows[16] != 0) return;
    if (sequenceArguments == 0) sequenceArguments = gUiWindowDefaultSequenceArguments;
    initMessage.sequenceArguments = sequenceArguments;
    UiObj_Create(0, 0x1c0, (u32)UiWindow_HandleBattleStartBannerSequenceMessage, &initMessage);
}

s32 UiWindow_IsBattleStartBannerSequenceAbsent(void)
{
    switch (gUiWindows[16]) {
    default: return 0;
    case 0: return 1;
    }
}

extern void UiWindow_HandleBattleStartTextSequenceMessage(void);

void UiWindow_CreateBattleStartTextSequenceIfAbsent(char *sequenceArguments)
{
    UiWindowSequenceInitMessage initMessage;

    if (gUiWindows[15] != 0) return;
    if (sequenceArguments == 0) sequenceArguments = gUiWindowDefaultSequenceArguments;
    initMessage.sequenceArguments = sequenceArguments;
    initMessage.sequenceMode = 0;
    UiObj_Create(0, 0x20c, (u32)UiWindow_HandleBattleStartTextSequenceMessage, &initMessage);
}

s32 UiWindow_IsBattleStartTextSequenceAbsentForSceneMode(void)
{
    switch (gUiWindows[15]) {
    default: return 0;
    case 0: return 1;
    }
}

void UiWindow_CreateBattleStartTextSequenceModeOneIfAbsent(char *sequenceArguments)
{
    UiWindowSequenceInitMessage initMessage;

    if (gUiWindows[15] != 0) return;
    if (sequenceArguments == 0) sequenceArguments = gUiWindowDefaultSequenceArguments;
    initMessage.sequenceArguments = sequenceArguments;
    initMessage.sequenceMode = 1;
    UiObj_Create(0, 0x20c, (u32)UiWindow_HandleBattleStartTextSequenceMessage, &initMessage);
}

s32 UiWindow_IsBattleStartTextSequenceAbsent(void)
{
    switch (gUiWindows[15]) {
    default: return 0;
    case 0: return 1;
    }
}

extern void UiWindow_HandleMessageIndexSelectionMessage(void);

void UiWindow_CreateMessageIndexSelectionWindowIfAbsent(char *sequenceArguments)
{
    UiWindowSequenceInitMessage initMessage;

    if (gUiWindows[14] != 0) return;
    if (sequenceArguments == 0) sequenceArguments = gUiWindowDefaultSequenceArguments;
    initMessage.sequenceArguments = sequenceArguments;
    UiObj_Create(0, 0xe0, (u32)UiWindow_HandleMessageIndexSelectionMessage, &initMessage);
}

s32 UiWindow_IsMessageIndexSelectionWindowAbsent(void)
{
    switch (gUiWindows[14]) {
    default: return 0;
    case 0: return 1;
    }
}

extern void UiWindow_HandleFiveChoiceMessage(void);

void UiWindow_CreateFiveChoiceWindowIfAbsent(s32 choiceGroupIndex)
{
    UiWindowIndexedInitMessage initMessage;

    if (gUiWindows[4] != 0) return;
    initMessage.recordIndex = choiceGroupIndex;
    UiObj_Create(0, 0x84, (u32)UiWindow_HandleFiveChoiceMessage, &initMessage);
}

s32 UiWindow_IsFiveChoiceWindowAbsent(void)
{
    switch (gUiWindows[4]) {
    default: return 0;
    case 0: return 1;
    }
}

s32 UiWindow_GetFiveChoiceIndexIfAbsent(void)
{
    if (UiWindow_IsFiveChoiceWindowAbsent() != 0) return gUiWindowSharedTextChoiceAndSequenceStorage.fiveChoiceIndex;
    return -1;
}

extern void UiWindow_HandleSavedCounterAdjustmentMessage(void);

void UiWindow_CreateSavedCounterAdjustmentWindow(s32 adjustmentRecordId)
{
    UiWindowIndexedInitMessage initMessage;

    if (gUiWindows[3] != 0) return;
    initMessage.recordIndex = adjustmentRecordId;
    UiObj_Create(0, 0x84, (u32)UiWindow_HandleSavedCounterAdjustmentMessage, &initMessage);
}

s32 UiWindow_IsSavedCounterAdjustmentWindowAbsent(void)
{
    switch (gUiWindows[3]) {
    default: return 0;
    case 0: return 1;
    }
}

extern void UiWindow_HandleTimedBattleStartSequenceMessage(void);

void UiWindow_CreateTimedBattleStartSequenceIfAbsent(void)
{
    if (gUiWindows[13] != 0) return;
    UiObj_Create(0, 0x1a8, (u32)UiWindow_HandleTimedBattleStartSequenceMessage, 0);
}

s32 UiWindow_IsTimedBattleStartSequenceAbsent(void)
{
    switch (gUiWindows[13]) {
    default: return 0;
    case 0: return 1;
    }
}

extern void UiWindow_HandleBattleClearSequenceMessage(void);

void UiWindow_CreateBattleClearSequence(char *sequenceArguments)
{
    UiWindowSequenceInitMessage initMessage;

#ifdef BUGFIX
    if (gUiWindows[12] != 0) return;
#else
    //! @bug Tests the timed battle start slot (13); the battle clear window registers in slot 12, so this guard never sees an open battle clear sequence.
    if (gUiWindows[13] != 0) return;
#endif
    if (sequenceArguments == 0) sequenceArguments = gUiWindowDefaultSequenceArguments;
    initMessage.sequenceArguments = sequenceArguments;
    UiObj_Create(0, 0x1a8, (u32)UiWindow_HandleBattleClearSequenceMessage, &initMessage);
}
