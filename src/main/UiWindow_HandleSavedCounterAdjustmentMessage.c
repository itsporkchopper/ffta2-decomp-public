#include "item_data.h"

typedef struct {
    u8 pad[0x7c];
    u8 adjustmentRecordId;
    u8 pad7d[3];
    void *resourceLoadRequest;
} SavedCounterAdjustmentWindowView;

typedef struct {
    u32 cmd;
    u32 adjustmentRecordId;
} Msg;

typedef struct { u32 pad[3]; void *savedCounterAdjustmentWindow; } G1;

extern G1 gUiWindows;
extern const u8 gUiWindowSavedCounterLoadDescriptor[];

extern void *ResourceLoad_Start(const void *descriptorAddress, s32 descriptorCount, void *receiver);
extern void ResourceLoad_RequestDestroy(void *group);
extern void UiObj_RequestDestroy(void *object);
extern u32 Stub_ReturnZero(void *o, s32 v);
extern s32 SaveData_SetCounterAdjustmentRecordId(u32 recordId);
extern void UiWindow_ApplySavedCounterAdjustment(AdjustmentRecord *self, u32 i);

u32 UiWindow_HandleSavedCounterAdjustmentMessage(SavedCounterAdjustmentWindowView *object, Msg *message)
{
    switch (message->cmd) {
    case 1:
        object->adjustmentRecordId = message->adjustmentRecordId;
        object->resourceLoadRequest = ResourceLoad_Start(gUiWindowSavedCounterLoadDescriptor, 1, object);
        gUiWindows.savedCounterAdjustmentWindow = object;
        break;
    case 7:
        if (SaveData_SetCounterAdjustmentRecordId(object->adjustmentRecordId) != 0) {
            AdjustmentRecord *adjustmentRecord = SystemData_GetAdjustmentRecord(object->adjustmentRecordId);
            u8 i = 0;
            goto cond;
        body:
            UiWindow_ApplySavedCounterAdjustment(adjustmentRecord, i);
            i++;
        cond:
            if (i < 4) goto body;
        }
        UiObj_RequestDestroy(object);
        break;
    case 2:
        if (object->resourceLoadRequest != 0) {
            ResourceLoad_RequestDestroy(object->resourceLoadRequest);
            object->resourceLoadRequest = 0;
        }
        gUiWindows.savedCounterAdjustmentWindow = 0;
        break;
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}
