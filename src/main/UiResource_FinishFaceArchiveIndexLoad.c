#include "types.h"
typedef struct FileEntrySlotView { u32 pad[4]; struct FileEntrySlotView *readDestinationAddress; } FileEntrySlotView;
typedef struct { u32 pad[3]; FileEntrySlotView *faceArchiveIndex; } UiMenuColorTables;
extern UiMenuColorTables gUiMenuColorCount;
extern void FileEntry_Close(void *slot);
void UiResource_FinishFaceArchiveIndexLoad(void)
{
    UiMenuColorTables *tables = &gUiMenuColorCount;
    FileEntrySlotView *fileEntry = tables->faceArchiveIndex;
    tables->faceArchiveIndex = fileEntry->readDestinationAddress;
    FileEntry_Close(fileEntry);
}
