#include "types.h"
typedef struct FileEntrySlotView { u32 pad[4]; struct FileEntrySlotView *readDestinationAddress; } FileEntrySlotView;
typedef struct { u16 menuColorCount; u16 pad; void *f4; FileEntrySlotView *menuColorTable; FileEntrySlotView *fc; FileEntrySlotView *f10; FileEntrySlotView *itemIconBhd00Table; FileEntrySlotView *itemIconBhd01Table; FileEntrySlotView *itemIconBhd02Table; } UiMenuColorTables;
extern UiMenuColorTables gUiMenuColorCount;
extern void FileEntry_Close(FileEntrySlotView *n);
extern u32 Mem_GetAllocationSize(FileEntrySlotView *p);
void UiResource_FinalizeMenuColorAndIconTableLoads(void)
{
    FileEntrySlotView *fileEntry = gUiMenuColorCount.menuColorTable;
    gUiMenuColorCount.menuColorTable = fileEntry->readDestinationAddress;
    FileEntry_Close(fileEntry);
    gUiMenuColorCount.menuColorCount = Mem_GetAllocationSize(gUiMenuColorCount.menuColorTable) >> 1;
    fileEntry = gUiMenuColorCount.itemIconBhd00Table;
    gUiMenuColorCount.itemIconBhd00Table = fileEntry->readDestinationAddress;
    FileEntry_Close(fileEntry);
    fileEntry = gUiMenuColorCount.itemIconBhd01Table;
    gUiMenuColorCount.itemIconBhd01Table = fileEntry->readDestinationAddress;
    FileEntry_Close(fileEntry);
    fileEntry = gUiMenuColorCount.itemIconBhd02Table;
    gUiMenuColorCount.itemIconBhd02Table = fileEntry->readDestinationAddress;
    FileEntry_Close(fileEntry);
}
