#include "types.h"

typedef struct {
    u8 pad[0xac];
    u8 sequenceState;
    u8 pad_ad[0x1a4 - 0xad];
    void *resourceLoadRequest;
} TimedBattleStartSequenceWindowView;

typedef struct {
    u32 cmd;
} Msg;

typedef struct { u32 pad[13]; void *timedBattleStartSequenceWindow; } G1;

extern G1 gUiWindows;
extern const u8 gUiWindowTimedBattleStartSequenceLoadDescriptor[];

extern void *ResourceLoad_Start(const void *descriptorAddress, s32 descriptorCount, void *receiver);
extern void ResourceLoad_RequestDestroy(void *group);
extern void *ResourceLoad_ReleaseAndRestoreDisplacedCommonBanks(void *group);
extern void UiWindow_ResetRequestState(void *requestWindow);
extern s32 UiSequence_ProcessCommands(void *sequenceObject);
extern void UiWindow_BuildTimedBattleStartSequence(void *sequenceWindow);
extern void UiObj_RequestDestroy(void *object);
extern u32 Stub_ReturnZero(void *o, s32 v);

u32 UiWindow_HandleTimedBattleStartSequenceMessage(TimedBattleStartSequenceWindowView *object, Msg *message)
{
    switch (message->cmd) {
    case 1:
        UiWindow_ResetRequestState(object);
        object->sequenceState = 0;
        object->resourceLoadRequest = ResourceLoad_Start(gUiWindowTimedBattleStartSequenceLoadDescriptor, 1, object);
        gUiWindows.timedBattleStartSequenceWindow = object;
        break;
    case 7:
        if (object->sequenceState == 0) {
            UiWindow_BuildTimedBattleStartSequence(object);
            object->sequenceState = 1;
        } else {
            if (object->resourceLoadRequest != 0) {
                ResourceLoad_RequestDestroy(object->resourceLoadRequest);
                object->resourceLoadRequest = 0;
            }
            UiObj_RequestDestroy(object);
            object->sequenceState = 3;
        }
        break;
    case 8:
        if (object->sequenceState == 1) {
            if (UiSequence_ProcessCommands(object) != 0) {
                if (object->resourceLoadRequest != 0) {
                    object->resourceLoadRequest = ResourceLoad_ReleaseAndRestoreDisplacedCommonBanks(object->resourceLoadRequest);
                }
                if (object->resourceLoadRequest != 0) {
                    object->sequenceState = 2;
                } else {
                    UiObj_RequestDestroy(object);
                    object->sequenceState = 3;
                }
            }
        }
        break;
    case 2:
        gUiWindows.timedBattleStartSequenceWindow = 0;
        break;
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}
