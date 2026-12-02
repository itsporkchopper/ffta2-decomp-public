#include "types.h"

typedef struct {
    u8 pad[0xac];
    u8 sequenceState;
    u8 pad_ad[0x1ac - 0xad];
    void *resourceLoadRequest;
} GameOverSequenceWindowView;

typedef struct {
    u32 cmd;
} Msg;

typedef struct { u32 pad[11]; void *gameOverSequenceWindow; } G1;

extern G1 gUiWindows;

extern void *ResourceLoad_Start(const void *descriptorAddress, s32 descriptorCount, void *receiver);
extern void ResourceLoad_RequestDestroy(void *group);
extern void UiWindow_ResetRequestState(void *requestWindow);
extern void UiSequence_ProcessCommands(void *sequenceObject);
extern void UiWindow_BuildGameOverSequence(void *sequenceWindow);
extern u32 Stub_ReturnZero(void *o, s32 v);

u32 UiWindow_HandleGameOverSequenceMessage(GameOverSequenceWindowView *object, Msg *message)
{
    switch (message->cmd) {
    case 1:
        UiWindow_ResetRequestState(object);
        object->sequenceState = 0;
        object->resourceLoadRequest = ResourceLoad_Start(0, 0, object);
        gUiWindows.gameOverSequenceWindow = object;
        break;
    case 7:
        UiWindow_BuildGameOverSequence(object);
        object->sequenceState = 1;
        break;
    case 8:
        UiSequence_ProcessCommands(object);
        break;
    case 4:
        object->sequenceState = 3;
        break;
    case 2:
        if (object->resourceLoadRequest != 0) {
            ResourceLoad_RequestDestroy(object->resourceLoadRequest);
            object->resourceLoadRequest = 0;
        }
        gUiWindows.gameOverSequenceWindow = 0;
        break;
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}
