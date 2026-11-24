#include "types.h"
typedef struct { s32 fileEntry; s32 buffer; u8 state; } UiLoadRequestView;
typedef struct { u8 pad[0x10]; s32 buffer; } UiFileEntryBufferView;
extern UiFileEntryBufferView *UiResource_LoadFileByMode(s32, s32, s32);
extern UiLoadRequestView *UiResource_GetFreeLoadRequest(void);
void UiResource_BeginFileLoadRequest(s32 path, s32 heapId) {
    UiFileEntryBufferView *fileEntry = UiResource_LoadFileByMode(path, heapId, 1);
    UiLoadRequestView *request = UiResource_GetFreeLoadRequest();
    request->buffer = fileEntry->buffer;
    request->fileEntry = (s32)fileEntry;
    request->state = 1;
}
