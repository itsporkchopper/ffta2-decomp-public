#pragma opt_propagation off
#include "types.h"

typedef struct {
    u32 pad;
    u16 sceneId;
} SceneTransitionRecordPrefixView;
typedef struct {
    u32 taskEntryAddress, taskStackSizeBytes, c;
} SceneTaskRegistrationView;
typedef struct {
    u8 pad[8];
    u32 state;
} SceneUpdateTaskStatePrefixView;

extern u32 gSceneDefaultRecordInitializationFlag;
extern u8 gSceneDefaultRecordStorage[];
extern SceneTransitionRecordPrefixView *gSceneCurrentRecordPointerStorage;
extern u16 gCurrentSceneId;
extern SceneTaskRegistrationView gSceneTable[];
extern u16 gRequestedSceneId;

extern void MI_CpuFill8(u8 *destination, u32 fillValue, u32 byteCount);
extern void SoftReset_ClearInhibit(u32 inhibitBitIndex);
extern void Task_Create(u32 heapId, u32 taskEntryAddress, u32 stackSizeBytes, u32 taskId);
extern void Task_KillById(u32 taskId);

void Scene_UpdateTask(SceneUpdateTaskStatePrefixView *self)
{
    SceneTaskRegistrationView *sceneTaskRecord;
    u32 zeroValue;
    switch (self->state) {
    case 0:
        zeroValue = 0;
        gSceneDefaultRecordInitializationFlag = zeroValue + 1;
        gSceneCurrentRecordPointerStorage = (SceneTransitionRecordPrefixView *)gSceneDefaultRecordStorage;
        MI_CpuFill8(gSceneDefaultRecordStorage, zeroValue, 8);
        gSceneCurrentRecordPointerStorage->sceneId = 1;
        self->state = 1;
        return;
    case 1:
        if (gSceneCurrentRecordPointerStorage->sceneId == 1) {
            zeroValue = 0;
        gSceneDefaultRecordInitializationFlag = zeroValue + 1;
            gSceneCurrentRecordPointerStorage = (SceneTransitionRecordPrefixView *)gSceneDefaultRecordStorage;
            MI_CpuFill8(gSceneDefaultRecordStorage, zeroValue, 8);
            gSceneCurrentRecordPointerStorage->sceneId = 1;
        }
        gCurrentSceneId = gSceneCurrentRecordPointerStorage->sceneId;
        if (gSceneCurrentRecordPointerStorage->sceneId == 9) {
            SoftReset_ClearInhibit(0);
        }
        sceneTaskRecord = &gSceneTable[gCurrentSceneId];
        Task_Create(0, sceneTaskRecord->taskEntryAddress, sceneTaskRecord->taskStackSizeBytes, 0x80);
        gRequestedSceneId = 0xffff;
        self->state = 3;
        return;
    case 3:
        if (gRequestedSceneId == 0xffff) {
            return;
        }
        if (!(gRequestedSceneId & 0x8000)) {
            return;
        }
        *(vu32 *)0x04000540 = 1;
        Task_KillById(0x80);
        gRequestedSceneId = gRequestedSceneId & 0x7fff;
        gSceneCurrentRecordPointerStorage->sceneId = gRequestedSceneId;
        self->state = 1;
        return;
    }
}
